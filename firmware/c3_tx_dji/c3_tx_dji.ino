/*
 * c3_tx_dji — DJI-style, self-centring transmitter for the existing esp-rc-link
 * receiver (firmware/esp8266_rx_ppm). Same hardware, same over-the-air packet,
 * so it talks to the already-deployed RX without reflashing it:
 *
 *   RcPacket { magic 0x52C7A5E1, ch[6] 1000..2000 us, crc16/MODBUS } = 18 bytes
 *   Wi-Fi channel 1, 100 Hz, unicast to the RX MAC.
 *
 * The throttle stick is spring-centred, so the TX fakes the two things a
 * normal RC link gives ArduPilot (details: docs/DJI_STYLE_TX.md):
 *
 *  1. Arming gate: while not armed, CH3 is forced to 1000 regardless of the
 *     stick, so the FC sees "throttle low" at the moment it arms.
 *
 *  2. "Centre = hold": CH5 tells the FC which flight mode to use for the
 *     selected throttle profile, and the profile is latched at arm time:
 *
 *       SW1 open   -> LOITER profile      CH5 = 1500 (FLTMODE4 -> Loiter)
 *                     CH3 = 1500 + stick/2, ramped from 1000 over 500 ms
 *       SW1 closed -> COLLECTIVE profile  CH5 = 2000 (FLTMODE6 -> Stabilize)
 *                     centre holds the throttle, stick up/down slews it at
 *                     400 us/s (full stick). Arm = idle 1000.
 *
 *     CH5 = 1000 (FLTMODE1) is what the RX emits during its failsafe, so set
 *     FLTMODE1 to RTL (or Loiter) on the FC.
 *
 *  Arm / disarm: SW2 to GND (each press edge toggles) or the CSC gesture
 *  (both sticks to bottom-inner / bottom-outer corners for 2 s). Two styles:
 *
 *    arm:switch (default)  CH6 = 2000 armed / 1000 disarmed  (RC6_OPTION = 41).
 *                          Right after arming the sticks are masked neutral and
 *                          CH3 is 1000 until they return to centre, so the CSC
 *                          corners never reach the FC during the pre-arm check.
 *
 *    arm:rudder            for old APM2 / Copter 3.2 with no arm switch. The TX
 *                          itself sends "throttle 1000 + full yaw right" for 2 s
 *                          to arm, and "throttle 1000 + full yaw left" for 2 s
 *                          to disarm. CH6 stays 1000, so the RX failsafe (all
 *                          switches 1000) selects FLTMODE1 (RTL) instead of
 *                          disarming.
 *
 * Fixed channel map (AETR + mode + arm):
 *   CH1 roll   = J2.X     CH4 yaw      = J1.X
 *   CH2 pitch  = J2.Y     CH5 mode     = SW1 (latched while armed)
 *   CH3 throttle          CH6 arm      = arm switch (arm:switch only)
 *
 * Hardware (same as c3_tx_rc): ESP32-C3 SuperMini, J1 = left stick
 * (X yaw, Y throttle), J2 = right stick (X roll, Y pitch), SW1/SW2 to GND.
 *
 * Build: arduino-cli compile --fqbn "esp32:esp32:esp32c3:CDCOnBoot=cdc" firmware/c3_tx_dji
 * Core:  esp32:esp32 2.0.17 (ESP-NOW v1, compatible with the ESP8266 RX)
 */

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <Preferences.h>

#include "monitor_page.h"   // generated from configurator/dji_monitor.html (see tools/embed_monitor.py)

namespace {

constexpr uint32_t kMagic = 0x52C7A5E1UL;
constexpr uint8_t  kDefaultRxMac[6] = {0x84, 0xCC, 0xA8, 0xB4, 0xD6, 0xE8};
constexpr uint8_t  kWifiChannel = 1;            // RX listens on channel 1

constexpr int  kAxisPin[4] = {0, 1, 3, 4};      // J1.X, J1.Y, J2.X, J2.Y
constexpr char kSrcName[6][6] = {"J1.X", "J1.Y", "J2.X", "J2.Y", "SW1", "SW2"};
constexpr int  kSw1Pin = 5;                     // profile: open = loiter, closed = collective
constexpr int  kSw2Pin = 6;                     // arm toggle: HIGH -> LOW edge
constexpr int  kLedPin = 8;                     // SuperMini onboard LED, active LOW

// Source indices
constexpr uint8_t kSrcJ1X = 0, kSrcJ1Y = 1, kSrcJ2X = 2, kSrcJ2Y = 3, kSrcSw1 = 4, kSrcSw2 = 5;

// Stick map: which physical axis feeds each function — {roll, pitch, throttle, yaw}.
// Values are source indices: 0 = J1.X, 1 = J1.Y, 2 = J2.X, 3 = J2.Y.
// Default = "swap throttle with yaw, rudder with pitch":
//     roll = J2.X, pitch = J1.Y, throttle = J1.X, yaw = J2.Y   ->  {2, 1, 0, 3}
// (the old Mode-2 layout was {2, 3, 1, 0}). Change with serial `axis:2,1,0,3` or the web page.
uint8_t fmap[4] = {kSrcJ2X, kSrcJ1Y, kSrcJ1X, kSrcJ2Y};

// Wi-Fi access point: serves the monitor / calibration page straight from the TX
// (open http://192.168.4.1 after joining BLIP-TX). Channel must equal kWifiChannel.
constexpr char     kApSsid[]     = "BLIP-TX";
constexpr char     kApPass[]     = "blip1234";
constexpr uint16_t kApBeaconMs   = 200;          // slower beacon = less idle radio time
bool     apEnabled = true;
bool     apOn = false;
WebServer *s_http = nullptr;

// Axis direction per axis (J1.X, J1.Y, J2.X, J2.Y): 0 = normal, 1 = inverted.
// Saved in NVS. Change it from the web page or with serial `inv:0,1,0,1`.
uint8_t inv[4] = {0, 0, 0, 0};

constexpr int kDeadzone = 15;       // raw ADC counts around the centre
constexpr int kPosSpan  = 900;      // default span: centre -> full up/right (ADC counts)
constexpr int kNegSpan  = 1200;     // default span: centre -> full down/left (ADC counts)
constexpr int kAvg      = 4;        // ADC samples averaged per axis (smoother + less channel jitter)
constexpr int kSendDelta = 10;      // us: a stick channel must move this much to count as "changed" (filters ADC noise)

// Calibration (serial: cal:c  cal:f  cal:done  cal:abort  cal:reset  cal?)
constexpr uint32_t kCalMagic      = 0x43414C31UL;   // "CAL1"
constexpr uint32_t kCalCaptureMs  = 15000;          // far-point capture auto-finishes after this
constexpr uint16_t kCalMinSpan    = 150;            // min counts on each side of centre to accept a span

constexpr int      kCenterGate = 150;            // |axis| (per-mille) counted as centred
constexpr int      kCscCorner  = 850;            // |axis| (per-mille) counted as a corner
constexpr uint32_t kCscHoldMs  = 2000;
constexpr uint32_t kPulseMs    = 2000;           // rudder arm / disarm stick command
constexpr float    kCollectiveRateUsPerS = 400.0f;
constexpr float    kLoiterRampMs = 500.0f;

// Power budget: the old sketch ran 160 MHz, 19.5 dBm and sent at 100 Hz continuously,
// which makes the SuperMini's LDO and radio run hot. Now:
//  - 80 MHz CPU (enough with Wi-Fi) and delay(1) in loop() so the CPU actually idles
//  - TX power defaults to 8.5 dBm (txp: sets 2..19.5 dBm, saved in NVS)
//  - policy: send immediately when a channel changes (up to 50 Hz), otherwise a
//    10 Hz keepalive — the RX failsafe is 300 ms, so 100 ms is plenty
constexpr uint32_t kTickMs       = 20;            // 50 Hz: sample sticks, run state machine
constexpr uint32_t kKeepaliveMs  = 100;           // resend at least 10 Hz when nothing changes
constexpr uint32_t kLogPeriodMs  = 1000;          // serial status line
constexpr uint32_t kCpuMhz       = 80;            // Wi-Fi needs >= 80 MHz; 160 MHz only adds heat
constexpr float    kDefaultTxDbm = 8.5f;          // TX power default in dBm (2..19.5)

enum ArmStyle : uint8_t { ARM_SWITCH = 0, ARM_RUDDER = 1 };
enum State : uint8_t {
  ST_DISARMED = 0,
  ST_RUDDER_ARM,      // rudder style: sending "throttle low + yaw right"
  ST_ARMED_WAIT,      // armed, sticks masked neutral until centred
  ST_ARMED_LIVE,      // armed, sticks live
  ST_RUDDER_DISARM,   // rudder style: sending "throttle low + yaw left"
};

struct __attribute__((packed)) RcPacket {
  uint32_t magic;
  uint16_t ch[6];
  uint16_t crc;
};

struct __attribute__((packed)) CalData {
  uint32_t magic;
  uint16_t center[4];
  uint16_t pos[4];    // centre -> max (ADC counts)
  uint16_t neg[4];    // centre -> min (ADC counts)
};

RcPacket pkt;
Preferences prefs;

uint8_t  rxMac[6] = {0x84, 0xCC, 0xA8, 0xB4, 0xD6, 0xE8};
ArmStyle armStyle = ARM_SWITCH;
State    state = ST_DISARMED;
bool     armedStab = false;         // profile latched at arm: true = collective / Stabilize
uint32_t stateSince = 0;
float    thrUs = 1000.0f;

uint16_t centerAdc[4] = {2048, 2048, 2048, 2048};
uint16_t posSpan[4] = {kPosSpan, kPosSpan, kPosSpan, kPosSpan};
uint16_t negSpan[4] = {kNegSpan, kNegSpan, kNegSpan, kNegSpan};
uint16_t rawAdc[4] = {0, 0, 0, 0};
int16_t  axis[4] = {0, 0, 0, 0};    // per-mille, -1000..1000, centre 0
bool     calLoaded = false;

// far-point capture (cal:f ... cal:done)
bool     calCapture = false;
uint32_t calDeadline = 0;
uint16_t capMin[4], capMax[4];

int      sw2Prev = HIGH;
bool     cscActive = false;
bool     cscFired = false;
uint32_t cscSince = 0;

float    txDbm = kDefaultTxDbm;
uint16_t lastSentCh[6];
bool     sentOnce = false;
uint32_t lastSendMs = 0;
uint32_t lastLog = 0;
volatile uint32_t txOk = 0;
volatile uint32_t txFail = 0;
volatile uint32_t txOkAll = 0;       // cumulative, for the HTTP status
volatile uint32_t txFailAll = 0;

uint32_t gUpdLastUs = 0, gUpdMaxUs = 0;
uint32_t gLoopLastUs = 0, gLoopMaxUs = 0;
uint32_t gPrevTickUs = 0;
uint32_t gSendsPerWin = 0;

/* ------------------------------------------------------------------------- */
/* helpers                                                                   */

static uint16_t crc16(const uint8_t *data, size_t len) {
  uint16_t crc = 0xFFFF;
  for (size_t i = 0; i < len; i++) {
    crc ^= data[i];
    for (int b = 0; b < 8; b++) crc = (crc & 1) ? (crc >> 1) ^ 0xA001 : (crc >> 1);
  }
  return crc;
}

static inline uint16_t sampleAdcFast(int pin) {
  uint32_t sum = 0;
  for (int i = 0; i < kAvg; i++) sum += analogRead(pin);
  return (uint16_t)(sum / kAvg);
}

static void calibration() {
  uint32_t sum[4] = {0, 0, 0, 0};
  const int n = 32;
  for (int s = 0; s < n; s++) {
    for (int i = 0; i < 4; i++) sum[i] += analogRead(kAxisPin[i]);
    delay(2);
  }
  for (int i = 0; i < 4; i++) centerAdc[i] = (uint16_t)(sum[i] / n);
}

// raw ADC -> per-mille of full deflection, -1000..1000, with deadzone
static inline int axisPermille(int idx) {
  const int d = (int)rawAdc[idx] - (int)centerAdc[idx];
  if (abs(d) < kDeadzone) return 0;
  const int span = (d > 0) ? posSpan[idx] : negSpan[idx];   // span follows the raw direction
  long out = (long)d * 1000L / (long)span;
  if (out > 1000) out = 1000;
  if (out < -1000) out = -1000;
  if (inv[idx]) out = -out;                                 // invert AFTER spanning, so the measured span stays matched
  return (int)out;
}

static void readAxes() {
  for (int i = 0; i < 4; i++) {
    rawAdc[i] = sampleAdcFast(kAxisPin[i]);
    axis[i] = (int16_t)axisPermille(i);
    if (calCapture) {
      if (rawAdc[i] < capMin[i]) capMin[i] = rawAdc[i];
      if (rawAdc[i] > capMax[i]) capMax[i] = rawAdc[i];
    }
  }
}

// Functional axes, already mapped through fmap[]: -1000..1000 per-mille.
static inline int axRoll()     { return axis[fmap[0]]; }
static inline int axPitch()    { return axis[fmap[1]]; }
static inline int axThrottle() { return axis[fmap[2]]; }
static inline int axYaw()      { return axis[fmap[3]]; }

static inline uint16_t axisToCh(int v) {
  return (uint16_t)(1500 + v / 2);    // -1000..1000 -> 1000..2000
}

// "Changed" test for the send-on-change policy. Sticks need kSendDelta us of
// movement (so ADC noise at rest does not keep the radio transmitting); the
// mode and arm channels must match exactly.
static bool channelsDiffer(const uint16_t a[6], const uint16_t b[6]) {
  for (int i = 0; i < 4; i++) {
    if (abs((int)a[i] - (int)b[i]) >= kSendDelta) return true;
  }
  return a[4] != b[4] || a[5] != b[5];
}

static inline bool allCentred() {
  return abs(axis[0]) <= kCenterGate && abs(axis[1]) <= kCenterGate &&
         abs(axis[2]) <= kCenterGate && abs(axis[3]) <= kCenterGate;
}

// Both sticks to bottom-inner or bottom-outer corners: throttle down, pitch
// down, yaw/roll fully deflected with opposite signs.
static inline bool cscHeld() {
  const int roll = axRoll(), pitch = axPitch(), thr = axThrottle(), yaw = axYaw();
  return (thr <= -kCscCorner) && (pitch <= -kCscCorner) &&
         (abs(yaw) >= kCscCorner) && (abs(roll) >= kCscCorner) &&
         ((yaw > 0) != (roll > 0));
}

static inline bool isArmedState(State s) {
  return s == ST_RUDDER_ARM || s == ST_ARMED_WAIT || s == ST_ARMED_LIVE;
}

static const char *stateName() {
  switch (state) {
    case ST_RUDDER_ARM:    return "RUDDER_ARM";
    case ST_ARMED_WAIT:    return "WAIT_CENTRE";
    case ST_ARMED_LIVE:    return "ARMED";
    case ST_RUDDER_DISARM: return "RUDDER_DISARM";
    default:               return "DISARMED";
  }
}

static bool profileStabNow() {
  // latched while armed, live switch while disarmed (after a disarm pulse too)
  if (isArmedState(state) || state == ST_RUDDER_DISARM) return armedStab;
  return digitalRead(kSw1Pin) == LOW;
}

/* ------------------------------------------------------------------------- */
/* DJI-style state machine                                                   */

static void toggleArm(uint32_t now) {
  if (isArmedState(state)) {
    if (armStyle == ARM_RUDDER && state != ST_RUDDER_ARM) state = ST_RUDDER_DISARM;
    else state = ST_DISARMED;
  } else {
    armedStab = (digitalRead(kSw1Pin) == LOW);
    state = (armStyle == ARM_RUDDER) ? ST_RUDDER_ARM : ST_ARMED_WAIT;
  }
  thrUs = 1000.0f;
  stateSince = now;
}

static void stepState(uint32_t now, uint32_t dtMs) {
  // SW2: every HIGH -> LOW edge toggles arm (works for a button or a toggle)
  const int sw2 = digitalRead(kSw2Pin);
  bool toggle = false;
  if (sw2Prev == HIGH && sw2 == LOW) toggle = true;
  sw2Prev = sw2;

  // CSC gesture: hold both sticks in a bottom corner for 2 s
  if (cscHeld()) {
    if (!cscActive) { cscActive = true; cscSince = now; cscFired = false; }
    if (!cscFired && (now - cscSince) >= kCscHoldMs) { cscFired = true; toggle = true; }
  } else {
    cscActive = false;
    cscFired = false;
  }

  if (toggle) toggleArm(now);

  switch (state) {
    case ST_RUDDER_ARM:
      if ((now - stateSince) >= kPulseMs) { state = ST_ARMED_WAIT; stateSince = now; }
      break;

    case ST_ARMED_WAIT:
      if (allCentred()) { state = ST_ARMED_LIVE; stateSince = now; thrUs = 1000.0f; }
      break;

    case ST_RUDDER_DISARM:
      if ((now - stateSince) >= kPulseMs) { state = ST_DISARMED; stateSince = now; }
      break;

    case ST_ARMED_LIVE:
      if (armedStab) {
        // COLLECTIVE: centre holds, up/down slews the throttle
        thrUs += (float)axThrottle() / 1000.0f * kCollectiveRateUsPerS * ((float)dtMs / 1000.0f);
        if (thrUs < 1000.0f) thrUs = 1000.0f;
        if (thrUs > 2000.0f) thrUs = 2000.0f;
      } else {
        // LOITER: centre = 1500, direct 1000..2000, ramped from 1000 after arming
        const float target = 1500.0f + (float)axThrottle() * 0.5f;
        float blend = (float)(now - stateSince) / kLoiterRampMs;
        if (blend > 1.0f) blend = 1.0f;
        thrUs = 1000.0f + (target - 1000.0f) * blend;
      }
      break;

    default:
      thrUs = 1000.0f;
      break;
  }
}

static void buildPacket() {
  const uint16_t mode = profileStabNow() ? 2000 : 1500;   // CH5
  const uint16_t armCh = (armStyle == ARM_SWITCH && isArmedState(state)) ? 2000 : 1000;

  uint16_t ch[6];
  switch (state) {
    case ST_RUDDER_ARM:
      ch[0] = 1500; ch[1] = 1500; ch[2] = 1000; ch[3] = 2000;   // yaw right
      break;
    case ST_RUDDER_DISARM:
      ch[0] = 1500; ch[1] = 1500; ch[2] = 1000; ch[3] = 1000;   // yaw left
      break;
    case ST_ARMED_WAIT:
      ch[0] = 1500; ch[1] = 1500; ch[2] = 1000; ch[3] = 1500;   // masked neutral
      break;
    case ST_ARMED_LIVE:
      ch[0] = axisToCh(axRoll());                               // roll
      ch[1] = axisToCh(axPitch());                              // pitch
      ch[2] = (uint16_t)(thrUs + 0.5f);                         // throttle
      ch[3] = axisToCh(axYaw());                                // yaw
      break;
    case ST_DISARMED:
    default:
      // live sticks for calibration / trim display, throttle forced low
      ch[0] = axisToCh(axRoll());
      ch[1] = axisToCh(axPitch());
      ch[2] = 1000;
      ch[3] = axisToCh(axYaw());
      break;
  }
  ch[4] = mode;
  ch[5] = armCh;

  for (int i = 0; i < 6; i++) pkt.ch[i] = ch[i];
  pkt.magic = kMagic;
  pkt.crc = crc16((const uint8_t *)&pkt, sizeof(pkt) - 2);
}

static void updateLed(uint32_t now) {
  bool on;
  switch (state) {
    case ST_ARMED_LIVE: on = true; break;
    case ST_ARMED_WAIT:
    case ST_RUDDER_ARM:
    case ST_RUDDER_DISARM: on = ((now % 200) < 100); break;   // fast blink
    default: on = ((now % 1000) < 100); break;                // slow blink
  }
  digitalWrite(kLedPin, on ? LOW : HIGH);                      // active LOW
}

/* ------------------------------------------------------------------------- */
/* calibration (NVS + serial):  cal:c  cal:f  cal:done  cal:abort  cal:reset  */
/* ------------------------------------------------------------------------- */

static void forceDisarm(uint32_t now) {
  if (isArmedState(state)) {
    state = ST_DISARMED;
    thrUs = 1000.0f;
    stateSince = now;
  }
}

static void saveCal() {
  CalData d;
  memset(&d, 0, sizeof(d));
  d.magic = kCalMagic;
  for (int i = 0; i < 4; i++) { d.center[i] = centerAdc[i]; d.pos[i] = posSpan[i]; d.neg[i] = negSpan[i]; }
  prefs.begin("rcdji", false);
  prefs.putBytes("cal", &d, sizeof(d));
  prefs.end();
}

static bool loadCal() {
  CalData d;
  prefs.begin("rcdji", true);
  const bool ok = prefs.getBytesLength("cal") == sizeof(d) &&
                  prefs.getBytes("cal", &d, sizeof(d)) == sizeof(d) &&
                  d.magic == kCalMagic;
  prefs.end();
  if (!ok) return false;
  for (int i = 0; i < 4; i++) {
    if (d.center[i] < 500 || d.center[i] > 3600) return false;
    if (d.pos[i] < kCalMinSpan || d.pos[i] > 2500) return false;
    if (d.neg[i] < kCalMinSpan || d.neg[i] > 2500) return false;
  }
  for (int i = 0; i < 4; i++) { centerAdc[i] = d.center[i]; posSpan[i] = d.pos[i]; negSpan[i] = d.neg[i]; }
  return true;
}

// TX power: 2..19.5 dBm, in 0.25 dBm steps. Lower = cooler and less range.
static void applyTxPower() {
  int q = (int)(txDbm * 4.0f + 0.5f);
  if (q < 8) q = 8;
  if (q > 78) q = 78;
  const esp_err_t e = esp_wifi_set_max_tx_power((int8_t)q);
  if (e != ESP_OK) Serial.printf("txp: set failed (%d)\n", (int)e);
}

static void printTxp() {
  Serial.printf("txp: %.1f\n", txDbm);
}

// "axis: 2,1,0,3"  (roll, pitch, throttle, yaw <- source index J1.X=0 J1.Y=1 J2.X=2 J2.Y=3)
static void printAxis() {
  Serial.printf("axis: %u,%u,%u,%u\n", fmap[0], fmap[1], fmap[2], fmap[3]);
}

static void saveAxis() {
  prefs.begin("rcdji", false);
  prefs.putBytes("fmap", fmap, 4);
  prefs.end();
}

// "inv: 0,0,0,0"  (J1.X, J1.Y, J2.X, J2.Y)
static void printInv() {
  Serial.printf("inv: %u,%u,%u,%u\n", inv[0], inv[1], inv[2], inv[3]);
}

static void saveInv() {
  prefs.begin("rcdji", false);
  prefs.putBytes("inv", inv, 4);
  prefs.end();
}

// "cal: c=2048,2048,2048,2048 pos=900,900,900,900 neg=1200,1200,1200,1200"
static void printCal() {
  Serial.print("cal: c=");
  for (int i = 0; i < 4; i++) Serial.printf("%s%u", i ? "," : "", centerAdc[i]);
  Serial.print(" pos=");
  for (int i = 0; i < 4; i++) Serial.printf("%s%u", i ? "," : "", posSpan[i]);
  Serial.print(" neg=");
  for (int i = 0; i < 4; i++) Serial.printf("%s%u", i ? "," : "", negSpan[i]);
  Serial.println();
}

// cal:c — sticks at rest: average 32 samples per axis and store the centre
static void calDoCentre() {
  forceDisarm(millis());
  uint32_t sum[4] = {0, 0, 0, 0};
  const int n = 32;
  for (int s = 0; s < n; s++) {
    for (int i = 0; i < 4; i++) sum[i] += analogRead(kAxisPin[i]);
    delay(2);
  }
  for (int i = 0; i < 4; i++) centerAdc[i] = (uint16_t)(sum[i] / n);
  saveCal();
  Serial.println("cal: centre saved");
  printCal();
}

// cal:f — start tracking min/max raw ADC per axis
static void calStartFar() {
  forceDisarm(millis());
  for (int i = 0; i < 4; i++) { capMin[i] = 4095; capMax[i] = 0; }
  calCapture = true;
  calDeadline = millis() + kCalCaptureMs;
  Serial.println("cal: far capture started");
}

// cal:done (or 15 s timeout) — turn the captured min/max into spans and store
static void calFinishFar() {
  if (!calCapture) return;
  calCapture = false;
  for (int i = 0; i < 4; i++) {
    const int c = centerAdc[i];
    if ((int)capMax[i] > c + kCalMinSpan) posSpan[i] = (uint16_t)((int)capMax[i] - c);
    if ((int)capMin[i] < c - (int)kCalMinSpan) negSpan[i] = (uint16_t)(c - (int)capMin[i]);
    capMin[i] = 0;
    capMax[i] = 0;
  }
  saveCal();
  Serial.println("cal: far saved");
  printCal();
}

/* ------------------------------------------------------------------------- */
/* settings (NVS) + serial                                                   */

static void loadPrefs() {
  prefs.begin("rcdji", true);
  const uint8_t as = prefs.getUChar("arm", (uint8_t)ARM_SWITCH);
  if (as <= (uint8_t)ARM_RUDDER) armStyle = (ArmStyle)as;
  if (prefs.getBytesLength("rxmac") == 6) prefs.getBytes("rxmac", rxMac, 6);
  uint8_t iv[4];
  if (prefs.getBytesLength("inv") == 4 && prefs.getBytes("inv", iv, 4) == 4) {
    for (int i = 0; i < 4; i++) inv[i] = iv[i] ? 1 : 0;
  }
  const float tp = prefs.getFloat("txp", kDefaultTxDbm);
  if (tp >= 2.0f && tp <= 19.5f) txDbm = tp;
  uint8_t fm[4];
  if (prefs.getBytesLength("fmap") == 4 && prefs.getBytes("fmap", fm, 4) == 4) {
    const bool ok = fm[0] < 4 && fm[1] < 4 && fm[2] < 4 && fm[3] < 4 &&
                    fm[0] != fm[1] && fm[0] != fm[2] && fm[0] != fm[3] &&
                    fm[1] != fm[2] && fm[1] != fm[3] && fm[2] != fm[3];
    if (ok) for (int i = 0; i < 4; i++) fmap[i] = fm[i];
  }
  apEnabled = prefs.getBool("ap", true);
  prefs.end();
  calLoaded = loadCal();
}

static void saveArm() {
  prefs.begin("rcdji", false);
  prefs.putUChar("arm", (uint8_t)armStyle);
  prefs.end();
}

static void printMap() {
  Serial.println("map: J2.X J2.Y J1.Y J1.X SW1 SW2");
}

static void printArm() {
  Serial.printf("arm: %s\n", armStyle == ARM_RUDDER ? "rudder" : "switch");
}

static void printMac() {
  Serial.printf("rxmac: %02X:%02X:%02X:%02X:%02X:%02X\n",
                rxMac[0], rxMac[1], rxMac[2], rxMac[3], rxMac[4], rxMac[5]);
}

static bool setRxMac(const uint8_t m[6]) {
  esp_now_del_peer(rxMac);
  memcpy(rxMac, m, 6);
  prefs.begin("rcdji", false);
  prefs.putBytes("rxmac", rxMac, 6);
  prefs.end();
  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, rxMac, 6);
  peer.channel = kWifiChannel;
  peer.ifidx = WIFI_IF_STA;
  peer.encrypt = false;
  return esp_now_add_peer(&peer) == ESP_OK;
}

static void processCmd(const String &raw) {
  String cmd = raw;
  cmd.trim();
  if (cmd == "map?") {
    printMap();
  } else if (cmd.startsWith("map:")) {
    Serial.println("err: c3_tx_dji has a fixed AETR map: J2.X J2.Y J1.Y J1.X SW1 SW2");
  } else if (cmd == "centres?") {
    Serial.printf("centres: %u %u %u %u\n", centerAdc[0], centerAdc[1], centerAdc[2], centerAdc[3]);
  } else if (cmd == "arm?") {
    printArm();
  } else if (cmd == "arm:switch") {
    armStyle = ARM_SWITCH; saveArm(); printArm();
  } else if (cmd == "arm:rudder") {
    armStyle = ARM_RUDDER; saveArm(); printArm();
  } else if (cmd == "rxmac?") {
    printMac();
  } else if (cmd.startsWith("rxmac:")) {
    unsigned int m[6];
    if (sscanf(cmd.c_str() + 6, "%x:%x:%x:%x:%x:%x",
               &m[0], &m[1], &m[2], &m[3], &m[4], &m[5]) == 6) {
      uint8_t nm[6];
      for (int i = 0; i < 6; i++) nm[i] = (uint8_t)m[i];
      if (setRxMac(nm)) { Serial.println("rxmac saved"); printMac(); }
      else Serial.println("err: rxmac add_peer failed");
    } else {
      Serial.println("err: rxmac:AA:BB:CC:DD:EE:FF");
    }
  } else if (cmd == "cal?") {
    printCal();
  } else if (cmd == "cal:c") {
    calDoCentre();
  } else if (cmd == "cal:f") {
    calStartFar();
  } else if (cmd == "cal:done") {
    calFinishFar();
  } else if (cmd == "cal:abort") {
    calCapture = false;
    for (int i = 0; i < 4; i++) { capMin[i] = 0; capMax[i] = 0; }
    Serial.println("cal: far capture aborted");
  } else if (cmd == "cal:reset") {
    calCapture = false;
    for (int i = 0; i < 4; i++) { posSpan[i] = kPosSpan; negSpan[i] = kNegSpan; }
    calDoCentre();
    Serial.println("cal: reset to defaults");
  } else if (cmd == "inv?") {
    printInv();
  } else if (cmd.startsWith("inv:")) {
    unsigned int v[4];
    if (sscanf(cmd.c_str() + 4, "%u,%u,%u,%u", &v[0], &v[1], &v[2], &v[3]) == 4) {
      for (int i = 0; i < 4; i++) inv[i] = v[i] ? 1 : 0;
      saveInv();
      Serial.println("inv saved");
      printInv();
    } else {
      Serial.println("err: inv:0,1,0,1 (one bit per axis J1.X, J1.Y, J2.X, J2.Y)");
    }
  } else if (cmd == "txp?") {
    printTxp();
  } else if (cmd.startsWith("txp:")) {
    const float v = atof(cmd.c_str() + 4);
    if (v >= 2.0f && v <= 19.5f) {
      txDbm = v;
      applyTxPower();
      prefs.begin("rcdji", false);
      prefs.putFloat("txp", txDbm);
      prefs.end();
      Serial.println("txp saved");
      printTxp();
    } else {
      Serial.println("err: txp:2..19.5 (dBm)");
    }
  } else if (cmd == "axis?") {
    printAxis();
  } else if (cmd.startsWith("axis:")) {
    unsigned int v[4];
    if (sscanf(cmd.c_str() + 5, "%u,%u,%u,%u", &v[0], &v[1], &v[2], &v[3]) == 4 &&
        v[0] < 4 && v[1] < 4 && v[2] < 4 && v[3] < 4 &&
        v[0] != v[1] && v[0] != v[2] && v[0] != v[3] &&
        v[1] != v[2] && v[1] != v[3] && v[2] != v[3]) {
      for (int i = 0; i < 4; i++) fmap[i] = (uint8_t)v[i];
      saveAxis();
      Serial.println("axis saved");
      printAxis();
    } else {
      Serial.println("err: axis:r,p,t,y using 0..3 once each (0=J1.X 1=J1.Y 2=J2.X 3=J2.Y)");
    }
  } else if (cmd == "ap?") {
    Serial.printf("ap: %d\n", apEnabled ? 1 : 0);
  } else if (cmd == "ap:0" || cmd == "ap:1") {
    apEnabled = (cmd.charAt(3) == '1');
    prefs.begin("rcdji", false);
    prefs.putBool("ap", apEnabled);
    prefs.end();
    Serial.printf("ap: %d saved (applies after reboot)\n", apEnabled ? 1 : 0);
  } else if (cmd == "cal:status") {
    Serial.printf("cal: capture=%u centre=%u,%u,%u,%u pos=%u,%u,%u,%u neg=%u,%u,%u,%u inv=%u,%u,%u,%u\n",
                  calCapture ? 1u : 0u,
                  centerAdc[0], centerAdc[1], centerAdc[2], centerAdc[3],
                  posSpan[0], posSpan[1], posSpan[2], posSpan[3],
                  negSpan[0], negSpan[1], negSpan[2], negSpan[3],
                  inv[0], inv[1], inv[2], inv[3]);
  } else if (cmd == "help" || cmd == "?") {
    Serial.println("cmds: map? centres? arm? arm:switch arm:rudder rxmac? rxmac:AA:BB:CC:DD:EE:FF inv? inv:0,1,0,1 axis? axis:2,1,0,3 txp? txp:8.5 ap? ap:0 ap:1 cal? cal:c cal:f cal:done cal:abort cal:reset cal:status help");
  } else {
    Serial.println("err: unknown cmd (try help)");
  }
}

static void handleSerial() {
  static String line;
  while (Serial.available()) {
    char c = (char)Serial.read();
    if (c == '\n') { if (line.length()) processCmd(line); line = ""; }
    else if (c != '\r') line += c;
    if (line.length() > 80) line = "";
  }
}

static void onDataSent(const uint8_t *mac, esp_now_send_status_t status) {
  (void)mac;
  if (status == ESP_NOW_SEND_SUCCESS) { txOk++; txOkAll++; }
  else { txFail++; txFailAll++; }
}

static void logStatus() {
  Serial.print("raw:");
  for (int i = 0; i < 4; i++) {
    Serial.printf(" %s=%d/%dmV", kSrcName[i], rawAdc[i], analogReadMilliVolts(kAxisPin[i]));
  }
  Serial.printf(" SW1=%d SW2=%d ch:", digitalRead(kSw1Pin), digitalRead(kSw2Pin));
  for (int i = 0; i < 6; i++) Serial.printf(" %u", pkt.ch[i]);
  const uint32_t ok = txOk, fail = txFail;
  txOk = txFail = 0;
  Serial.printf(" tx=%lu|%lu rate=%luHz upd=%lu/%luus loop=%lu/%luus state=%s profile=%s arm=%s\n",
                (unsigned long)ok, (unsigned long)fail,
                (unsigned long)gSendsPerWin,
                (unsigned long)gUpdLastUs, (unsigned long)gUpdMaxUs,
                (unsigned long)gLoopLastUs, (unsigned long)gLoopMaxUs,
                stateName(), profileStabNow() ? "collective" : "loiter",
                armStyle == ARM_RUDDER ? "rudder" : "switch");
  gUpdMaxUs = 0;
  gLoopMaxUs = 0;
  gSendsPerWin = 0;
}

/* ------------------------------------------------------------------------- */
/* Wi-Fi access point + HTTP API: the monitor page is served from flash, so  */
/* calibration / invert / stick map work without a USB cable.                */
/* ------------------------------------------------------------------------- */

static void apApply() {
  if (!apEnabled) {
    apOn = false;
    Serial.println("ap: off");
    return;
  }
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(kApSsid, kApPass, kWifiChannel);
  wifi_config_t cfg;
  if (esp_wifi_get_config(WIFI_IF_AP, &cfg) == ESP_OK) {
    cfg.ap.beacon_interval = kApBeaconMs;
    esp_wifi_set_config(WIFI_IF_AP, &cfg);
  }
  apOn = true;
  Serial.printf("ap: on  ssid=%s  pass=%s  http://%s  ch=%u\n",
                kApSsid, kApPass, WiFi.softAPIP().toString().c_str(), kWifiChannel);
}

static void jsonU16(String &j, const char *key, const uint16_t *v, int n) {
  j += ",\""; j += key; j += "\":[";
  for (int i = 0; i < n; i++) { if (i) j += ','; j += v[i]; }
  j += ']';
}

static void jsonU8(String &j, const char *key, const uint8_t *v, int n) {
  j += ",\""; j += key; j += "\":[";
  for (int i = 0; i < n; i++) { if (i) j += ','; j += v[i]; }
  j += ']';
}

static void handleStatus() {
  String j;
  j.reserve(600);
  j += "{\"ok\":true";
  j += ",\"state\":\""; j += stateName(); j += '"';
  j += ",\"profile\":\""; j += profileStabNow() ? "collective" : "loiter"; j += '"';
  j += ",\"arm\":\""; j += armStyle == ARM_RUDDER ? "rudder" : "switch"; j += '"';
  jsonU16(j, "ch", pkt.ch, 6);
  jsonU16(j, "raw", rawAdc, 4);
  j += ",\"mv\":[";
  for (int i = 0; i < 4; i++) { if (i) j += ','; j += analogReadMilliVolts(kAxisPin[i]); }
  j += ']';
  j += ",\"cal\":{\"c\":[";
  for (int i = 0; i < 4; i++) { if (i) j += ','; j += centerAdc[i]; }
  j += "],\"pos\":[";
  for (int i = 0; i < 4; i++) { if (i) j += ','; j += posSpan[i]; }
  j += "],\"neg\":[";
  for (int i = 0; i < 4; i++) { if (i) j += ','; j += negSpan[i]; }
  j += "]}";
  jsonU8(j, "inv", inv, 4);
  jsonU8(j, "axis", fmap, 4);
  j += ",\"txp\":"; j += String(txDbm, 1);
  j += ",\"ap\":"; j += apOn ? 1 : 0;
  j += ",\"capture\":"; j += calCapture ? 1 : 0;
  int32_t left = calCapture ? (int32_t)(calDeadline - millis()) : 0;
  if (left < 0) left = 0;
  j += ",\"capms\":"; j += (uint32_t)left;
  if (calCapture) {
    jsonU16(j, "capmin", capMin, 4);
    jsonU16(j, "capmax", capMax, 4);
  } else {
    j += ",\"capmin\":[0,0,0,0],\"capmax\":[0,0,0,0]";
  }
  j += ",\"oktx\":"; j += (uint32_t)txOkAll;
  j += ",\"failtx\":"; j += (uint32_t)txFailAll;
  j += '}';
  s_http->sendHeader("Access-Control-Allow-Origin", "*");
  s_http->sendHeader("Cache-Control", "no-store");
  s_http->send(200, "application/json", j);
}

static void handleCmd() {
  s_http->sendHeader("Access-Control-Allow-Origin", "*");
  if (!s_http->hasArg("c")) {
    s_http->send(400, "application/json", "{\"ok\":false,\"err\":\"missing c\"}");
    return;
  }
  processCmd(s_http->arg("c"));
  s_http->send(200, "application/json", "{\"ok\":true}");
}

static void handleRoot() {
  s_http->sendHeader("Access-Control-Allow-Origin", "*");
  s_http->sendHeader("Cache-Control", "no-cache");
  s_http->send_P(200, PSTR("text/html"), INDEX_HTML);
}

static void httpSetup() {
  if (s_http) return;
  s_http = new WebServer(80);
  s_http->on("/", HTTP_GET, handleRoot);
  s_http->on("/api/status", HTTP_GET, handleStatus);
  s_http->on("/api/cmd", HTTP_GET, handleCmd);
  s_http->begin();
}

} // namespace

void setup() {
  setCpuFrequencyMhz(kCpuMhz);
  Serial.begin(115200);
  delay(50);

  pinMode(kSw1Pin, INPUT_PULLUP);
  pinMode(kSw2Pin, INPUT_PULLUP);
  pinMode(kLedPin, OUTPUT);
  digitalWrite(kLedPin, HIGH);   // active low: off

  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);
  for (int i = 0; i < 4; i++) {
    analogSetPinAttenuation(kAxisPin[i], ADC_11db);
    pinMode(kAxisPin[i], INPUT);
  }

  loadPrefs();

  if (!calLoaded) {
    Serial.println("\nC3 DJI TX: keep sticks centred for centre-cal...");
    delay(500);
    calibration();
  }
  Serial.printf("centres ADC: %u %u %u %u\n", centerAdc[0], centerAdc[1], centerAdc[2], centerAdc[3]);
  printCal();
  printInv();
  printAxis();
  printTxp();

  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);          // ESP-NOW wants the radio awake; power is saved with rate + TX power instead
  esp_wifi_set_channel(kWifiChannel, WIFI_SECOND_CHAN_NONE);
  applyTxPower();
  apApply();                     // SoftAP on the same channel (1) + HTTP server, before ESP-NOW starts

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW init failed");
    return;
  }
  esp_now_register_send_cb(onDataSent);

  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, rxMac, 6);
  peer.channel = kWifiChannel;
  peer.ifidx = WIFI_IF_STA;
  peer.encrypt = false;
  if (esp_now_add_peer(&peer) != ESP_OK) {
    Serial.println("add_peer failed");
  }
  httpSetup();

  sw2Prev = digitalRead(kSw2Pin);
  state = ST_DISARMED;

  Serial.printf("C3 DJI TX ready. MAC %s  cpu=%luMHz  ch=%u\n",
                WiFi.macAddress().c_str(), (unsigned long)getCpuFrequencyMhz(), kWifiChannel);
  printMac();
  printMap();
  printArm();

  lastLog = millis();
}

void loop() {
  static uint32_t lastTick = 0;
  const uint32_t now = millis();
  handleSerial();
  if (s_http) s_http->handleClient();

  if ((now - lastTick) >= kTickMs) {
    lastTick = now;
    const uint32_t a0 = micros();
    uint32_t dtMs = (uint32_t)((a0 - gPrevTickUs) / 1000UL);
    gPrevTickUs = a0;
    if (dtMs > 50) dtMs = 50;

    readAxes();
    stepState(now, dtMs);
    buildPacket();

    // Send on change (up to 50 Hz); otherwise a 10 Hz keepalive keeps the RX out of failsafe.
    const bool changed = !sentOnce || channelsDiffer(pkt.ch, lastSentCh);
    if (changed || (now - lastSendMs) >= kKeepaliveMs) {
      gUpdLastUs = micros() - a0;
      if (gUpdLastUs > gUpdMaxUs) gUpdMaxUs = gUpdLastUs;
      memcpy(lastSentCh, pkt.ch, sizeof(lastSentCh));
      sentOnce = true;
      lastSendMs = now;
      esp_now_send(rxMac, (uint8_t *)&pkt, sizeof(pkt));
      gSendsPerWin++;
    }
  }

  updateLed(now);

  if (calCapture && (int32_t)(now - calDeadline) >= 0) {
    calFinishFar();     // 15 s capture window elapsed — keep what was reached
  }

  if ((now - lastLog) >= kLogPeriodMs) {
    lastLog = now;
    gLoopLastUs = micros() - gPrevTickUs;
    if (gLoopLastUs > gLoopMaxUs) gLoopMaxUs = gLoopLastUs;
    logStatus();
  }

  delay(1);             // yield so the idle task can WFI — a tight loop() spins the CPU at full power
}
