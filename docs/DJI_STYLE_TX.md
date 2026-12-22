# DJI-style self-centring TX — `firmware/c3_tx_dji`

`c3_tx_dji` is a second transmitter firmware for the **same hardware and the same
receiver** (`firmware/esp8266_rx_ppm`). Flash it on the C3 SuperMini and it talks
to the deployed ESP8266 RX without touching the RX.

It exists because the sticks are **spring-centred**: there is no "throttle at
minimum" position and no "hold" position. The TX fakes both for ArduPilot:

1. **Arming gate** — while not armed, CH3 is always 1000. The FC sees throttle
   low at the moment it arms.
2. **Centre = hold** — the TX picks the throttle law and tells the FC which
   flight mode goes with it on CH5. The profile is latched at arm time.

## Wire compatibility (unchanged from `c3_tx_rc`)

| | |
|---|---|
| Packet | `RcPacket { uint32_t magic = 0x52C7A5E1; uint16_t ch[6]; uint16_t crc; }` — 18 bytes |
| CRC | CRC-16/MODBUS (poly 0xA001, init 0xFFFF) over the first 16 bytes |
| Radio | ESP-NOW, Wi-Fi **channel 1**, on change up to 50 Hz + 10 Hz keepalive, unicast to the RX MAC |
| RX MAC | default `84:CC:A8:B4:D6:E8` (same constant as `c3_tx_rc`), change with `rxmac:` |
| Pins | J1.X IO0, J1.Y IO1, J2.X IO3, J2.Y IO4, SW1 IO5, SW2 IO6, LED IO8 |
| Toolchain | `esp32:esp32` **2.0.17** (ESP-NOW v1 ↔ ESP8266), `CDCOnBoot=cdc` |

## Channel map (AETR) and stick map

Output channels are always AETR + mode + arm; **which physical stick axis feeds
each function is configurable** (`fmap`, serial `axis:r,p,t,y` or the four
**stick map** dropdowns on the web page, saved in NVS).

| CH | PPM | Source (default) | Notes |
|---|---|---|---|
| 1 | ch[0] | roll ← **J2.X** | |
| 2 | ch[1] | pitch ← **J1.Y** | |
| 3 | ch[2] | throttle ← **J1.X** | processed (see below) |
| 4 | ch[3] | yaw ← **J2.Y** | |
| 5 | ch[4] | SW1 / latched | 1500 = loiter profile, 2000 = collective profile, **1000 = RX failsafe** |
| 6 | ch[5] | arm | 2000 armed / 1000 disarmed (`arm:switch`); always 1000 in `arm:rudder` |

**Default stick map** = *"swap throttle with yaw, rudder with pitch"*:
`axis: 2,1,0,3`

| Function | Axis | Index |
|---|---|---|
| roll | J2.X | 2 |
| pitch | J1.Y | 1 |
| throttle | J1.X | 0 |
| yaw | J2.Y | 3 |

The previous Mode-2-style layout is `axis: 2,3,1,0` (roll=J2.X, pitch=J2.Y,
throttle=J1.Y, yaw=J1.X); a "both sticks rotated 90°" layout is `axis: 3,2,0,1`.
The values must always be a permutation of 0..3 (J1.X=0, J1.Y=1, J2.X=2, J2.Y=3).
The throttle logic (arming gate, collective, Loiter ramp) and the CSC gesture
follow whichever axis is mapped to **throttle / pitch / roll / yaw**.

`ch[4]` is 1500 (not 1000) in normal use on purpose: the RX failsafe drives the
mode channel to 1000, which reserves **FLTMODE1** for RTL/Loiter.

## Throttle profiles (SW1, latched at arm)

| SW1 | Profile | CH5 → FC mode | CH3 throttle |
|---|---|---|---|
| **open** (default) | **LOITER** | 1500 → `FLTMODE4` | `1000` → `1500 + stick/2`; ramps from 1000 to the stick value over 500 ms after arming; centre = 1500 = hold altitude in Loiter |
| **closed to GND** | **COLLECTIVE** | 2000 → `FLTMODE6` | arm = 1000 (idle); centre **holds** the current throttle; push up / down slews it at **400 µs/s** at full stick. This is the Stabilize trick |

Flipping SW1 while armed does nothing until you disarm (so the FC's mode and the
TX's throttle law can never disagree).

## Arming and disarming

- **SW2 to GND** — every press edge toggles arm/disarm (works with a button or a
  latching switch).
- **CSC gesture** — hold the sticks so that **throttle and pitch are fully
  negative and roll / yaw are fully deflected with opposite signs** for 2 s —
  toggles arm as well. Which physical corners that is depends on the stick map
  (with the default `axis: 2,1,0,3`: left stick to its bottom-left corner, right
  stick to its top-left corner). The **▶ CSC arm gesture** button in the
  simulator shows the exact motion for the current map.

After an arm request the state machine is:

| State | CH1–4 | CH3 | CH6 | LED |
|---|---|---|---|---|
| `DISARMED` | live sticks | **1000** | 1000 | slow blink 1 Hz |
| `ARMED_WAIT` | neutral 1500 | **1000** | 2000 (`arm:switch`) | fast blink 5 Hz |
| `ARMED_LIVE` | live sticks | profile output | 2000 (`arm:switch`) | solid |
| `RUDDER_ARM` / `RUDDER_DISARM` | neutral, yaw ±full | **1000** | 1000 | fast blink 5 Hz |

`ARMED_WAIT` is the masking window: sticks are forced neutral and throttle low
until every stick has come back within ±15 % of centre, so the corners used for
the CSC gesture never reach the FC while it runs its "sticks must be neutral"
pre-arm check.

### Arm styles

`arm:switch` (default) — for current ArduPilot with an Arm/Disarm switch:

- CH6 = 2000 armed, 1000 disarmed → `RC6_OPTION = 41`.
- `ARMING_RUDDER = 0`.

`arm:rudder` — for old APM2 / ArduCopter 3.2, which has no arm-switch channel:

- The TX generates the stick command itself: on arm it holds **throttle 1000 +
  full yaw right for 2 s**, then releases (waits for centre).
- Disarm: **throttle 1000 + full yaw left for 2 s**.
- CH6 stays 1000, so the RX failsafe (which forces CH6 to 1000) never disarms.
- `ARMING_RUDDER = 2`, `RC6_OPTION = 0`.

## ArduPilot parameters (modern 4.x)

| Parameter | Value | Why |
|---|---|---|
| `FLTMODE_CH` | 5 | CH5 carries the flight mode |
| `FLTMODE1` | 6 (RTL) | **1000 = RX failsafe value** (Loiter = 5 is also fine) |
| `FLTMODE4` | 5 (Loiter) | 1500 = default loiter profile |
| `FLTMODE6` | 0 (Stabilize) | 2000 = collective profile |
| `FLTMODE2`, `FLTMODE3`, `FLTMODE5` | 5 (Loiter) | any unexpected value lands in Loiter |
| `RC6_OPTION` | 41 (`arm:switch`) / 0 (`arm:rudder`) | Arm/Disarm on CH6 |
| `ARMING_RUDDER` | 0 (`arm:switch`) / 2 (`arm:rudder`) | |
| `PILOT_THR_BHV` | 0 | normal FC throttle logic; the TX does the faking |
| `THR_DZ` | 50–80 | centre deadband in Loiter / AltHold |
| `PILOT_SPD_UP` / `PILOT_SPD_DN` | 2.5 / 2.5 m/s | climb / descent at full stick |
| `SERIALx_PROTOCOL` | 23 | only if you replace the PPM RX with a CRSF one; the PPM RX needs nothing |

For **old APM2 / Copter 3.2**: only `FLTMODE1/4/6` apply (0 = Stabilize,
5 = Loiter, 6 = RTL), and you must use `arm:rudder`.

## Link-loss failsafe (what the RX does)

After 300 ms without a valid packet the ESP8266 RX (`esp8266_rx_ppm.ino`) outputs:

```
ch[0..3] = 1500   ch[4] = 1000   ch[5] = 1000
```

- `ch[4] = 1000` → `FLTMODE1` → set it to **RTL** (or Loiter).
- `ch[5] = 1000` → with `arm:switch` ArduPilot's Arm/Disarm switch disarms on
  low, so a link loss mid-air stops the motors.
- With `arm:rudder`, CH6 is always 1000, so nothing disarms and the FC simply
  switches to `FLTMODE1` (RTL). **Use `arm:rudder` if you want RTL on link loss.**

The RX keeps emitting PPM during failsafe, so the FC never sees "no RC signal" —
it only reacts to these channel values. Changing that needs an RX reflash.

## LED (SuperMini onboard, GPIO8, active low)

| Pattern | State |
|---|---|
| slow blink 1 Hz | disarmed |
| fast blink 5 Hz | rudder pulse, or armed waiting for sticks centred |
| solid | armed and live |

## Serial console (115200, USB CDC)

Same 500 ms log line as `c3_tx_rc`, so the web configurator still shows the
channel bars and raw ADC values, with three fields appended:

```
raw: J1.X=... J1.Y=... J2.X=... J2.Y=... SW1=1 SW2=1 ch: 1500 1500 1000 1500 1500 1000 tx=10|0 rate=10Hz upd=120/300us loop=20000/20100us state=DISARMED profile=loiter arm=switch
```

Commands:

| Command | Effect |
|---|---|
| `map?` | prints the fixed map `J2.X J2.Y J1.Y J1.X SW1 SW2` |
| `centres?` | boot centre ADC values |
| `arm?` / `arm:switch` / `arm:rudder` | show / set arm style (saved in NVS) |
| `rxmac?` / `rxmac:AA:BB:CC:DD:EE:FF` | show / set RX MAC (saved in NVS) |
| `inv?` | print axis direction: `inv: 0,1,0,0` (J1.X, J1.Y, J2.X, J2.Y; 1 = inverted) |
| `inv:0,1,0,1` | set/invert axes (saved in NVS) — use it when a stick reads backwards |
| `axis?` | print the stick map: `axis: 2,1,0,3` = roll,pitch,throttle,yaw ← J2.X,J1.Y,J1.X,J2.Y |
| `axis:2,1,0,3` | set the stick map (a permutation of 0..3 = J1.X, J1.Y, J2.X, J2.Y; saved in NVS) |
| `ap?` / `ap:0` / `ap:1` | Wi-Fi access point on/off for the next boot (saved in NVS) |
| `txp?` | print TX power: `txp: 8.5` (dBm) |
| `txp:11` | set TX power 2…19.5 dBm (saved in NVS) — lower runs cooler, higher goes further |
| `cal?` | print the stored calibration: `cal: c=… pos=… neg=…` |
| `cal:status` | one line with capture state, calibration and invert flags |
| `cal:c` | **centre**: average 32 samples per axis (sticks at rest) and save |
| `cal:f` | **far points**: start capturing min/max raw ADC for up to 15 s |
| `cal:done` / `cal:abort` | finish & save the far capture / cancel it |
| `cal:reset` | restore default spans (900 / 1200) and re-sample the centre |
| `help` | list commands |

`map:` is rejected — the map is fixed AETR so the throttle and arm processing
always lands on the right channels.

## Wi-Fi access point (no USB needed)

The TX runs a small access point on the same channel as ESP-NOW, so you can
monitor and configure it from a phone or laptop without a cable:

| | |
|---|---|
| SSID / password | **BLIP-TX** / **blip1234** |
| Page | **http://192.168.4.1/** — the DJI monitor is served from the TX's flash |
| API | `GET /api/status` (JSON), `GET /api/cmd?c=<command>` (same commands as serial) |

1. Join Wi-Fi **BLIP-TX** (password `blip1234`).
2. Open **http://192.168.4.1** — the page auto-connects over Wi-Fi (the header
   chip shows *Live · TX Wi-Fi*). Everything works: Monitor, stick map, invert,
   TX power, Calibrate (centre / far points).
3. The original page on GitHub Pages / localhost can also reach it: from an
   **http** page (e.g. localhost) click **Wi-Fi TX**; an **https** page cannot
   call `http://192.168.4.1` (mixed content) — open the TX page directly instead.

Notes:

- The AP beacons every 200 ms (instead of 100 ms) to keep idle radio time down.
  SoftAP does cost a little power; turn it off with serial `ap:0` (reboot to
  apply, back on with `ap:1`).
- The ESP-NOW link and the AP share channel 1; the HTTP server never blocks the
  radio (requests are handled between 20 ms control ticks).
- The page in flash is generated from `configurator/dji_monitor.html` — after
  editing the HTML run `python3 tools/embed_monitor.py` before compiling.
- No encryption beyond WPA2-PSK with the fixed password — anyone who knows it
  can send config commands (calibration / invert / stick map, no arming). Fine
  for the bench; change `kApPass` in the sketch if you care.

## Stick calibration

The TX accepts per-axis calibration through the same serial port — the
**Calibrate** tab of `configurator/dji_monitor.html` drives these commands for
you, or you can type them by hand.

| Step | Serial | What the TX does |
|---|---|---|
| 1. Centre | `cal:c` | Sticks at rest → averages 32 ADC samples per axis, stores `centre[4]` |
| 2. Far points | `cal:f` … `cal:done` | Tracks `min` / `max` raw ADC per axis while you roll both sticks in full circles to every extreme; on `cal:done` (or after 15 s) stores `pos[i] = max − centre` and `neg[i] = centre − min` |
| Reset | `cal:reset` | `pos = 900`, `neg = 1200`, centre re-sampled at the current stick position |

How the numbers are used (`axisPermille` in the sketch):

```
d = rawAdc - centre        (outside a ±15 count deadzone)
span = d > 0 ? posSpan : negSpan
axis = clamp(d * 1000 / span, -1000..1000)
CH  = 1500 + axis / 2      → 1000..2000
```

- An axis is only updated during `cal:f` if it moved at least **150 counts** on
  that side of centre; otherwise its previous span is kept.
- Calibration lives in NVS (namespace `rcdji`, key `cal`, magic `CAL1`) and
  survives power cycles. When a stored calibration exists, the boot-time centre
  calibration is skipped.
- Starting a calibration command **disarms** the TX if it was armed. Do it on
  the bench with the props off.
- A summary line is printed at boot and after every change:
  `cal: c=2048,2048,2048,2048 pos=900,900,900,900 neg=1200,1200,1200,1200`
  (default values before the first calibration).

### Inverting an axis

If a stick moves the wrong way, flip it **after** calibration — do not rewire:

```
inv:0,1,0,0      # 1 = inverted, one bit per axis: J1.X, J1.Y, J2.X, J2.Y
inv?             # → inv: 0,1,0,0
```

The inversion is applied after the span lookup, so the span measured for the
physical direction stays matched. It is stored in NVS (`rcdji` / `inv`), so it
survives reboots. In the web page the four **invert axis** buttons under the
sticks do the same thing in one click (and toggle locally in the simulator).

### Why calibration might seem to do nothing

The `cal:` and `inv:` commands only exist in the current `c3_tx_dji` sketch.
If the TX still runs an older build it answers `err: unknown cmd (try help)` —
the Calibrate tab shows a red banner when it sees that. Reflash
`firmware/c3_tx_dji`, then reconnect. Also make sure you picked the TX port
(`usbmodem…`), not the RX (`usbserial…`).

## Build and flash

```sh
arduino-cli compile --fqbn "esp32:esp32:esp32c3:CDCOnBoot=cdc" firmware/c3_tx_dji
arduino-cli upload  -p /dev/cu.usbmodem1101 \
  --fqbn "esp32:esp32:esp32c3:CDCOnBoot=cdc" firmware/c3_tx_dji
```

- Keep both sticks **centred at boot** — the sketch calibrates the centre from
  32 samples at start-up, exactly like `c3_tx_rc`.
- If an axis reads backwards, set its entry in `kInv[4]` (top of the sketch) to 1
  and reflash.

## Tuning constants (top of `c3_tx_dji.ino`)

| Constant | Default | Effect |
|---|---|---|
| `kCollectiveRateUsPerS` | 400 | full-stick slew rate of the collective (1000→1500 in 1.25 s) |
| `kLoiterRampMs` | 500 | 1000 → stick value ramp after arming in the loiter profile |
| `kCenterGate` | 150 | \|axis\| per-mille that counts as centred (releases `ARMED_WAIT`) |
| `kCscCorner` | 850 | deflection that counts as a CSC corner |
| `kCscHoldMs` | 2000 | how long the CSC corners must be held |
| `kPulseMs` | 2000 | length of the rudder arm / disarm stick command |
| `kDeadzone`, `kPosSpan`, `kNegSpan` | 15, 900, 1200 | deadzone and the **default** spans replaced by `cal:c` / `cal:f` |
| `kCalCaptureMs`, `kCalMinSpan` | 15000, 150 | far-capture window and the minimum counts per side |
| `kCpuMhz`, `kDefaultTxDbm` | 80, 8.5 | CPU clock and default TX power (`txp:` overrides at runtime) |
| `kTickMs`, `kKeepaliveMs`, `kLogPeriodMs` | 20, 100, 1000 | sampling tick, idle resend period, serial log period |

## Power and heat

The SuperMini's 3.3 V LDO and the ESP32-C3 radio get noticeably warm when the
radio transmits continuously at full power, so `c3_tx_dji` is deliberately
thriftier than `c3_tx_rc`:

| What | Before (`c3_tx_rc`) | Now (`c3_tx_dji`) |
|---|---|---|
| CPU | 160 MHz, tight `loop()` | **80 MHz**, `delay(1)` in `loop()` so the idle task can WFI |
| TX power | 19.5 dBm | **8.5 dBm** default (`txp:` 2…19.5, saved in NVS) |
| Send policy | 100 Hz forever | immediately when a channel changes (≤ 50 Hz), else **10 Hz keepalive** (RX failsafe is 300 ms) |
| Sampling / state machine | 100 Hz | 50 Hz (`kTickMs = 20`) |
| Serial status line | every 500 ms | every 1000 ms |

Average current drops roughly from the 80–100 mA range to the 25–40 mA range
with the sticks at rest, and peak TX current drops with the power setting — the
board should only be slightly warm, not hot.

- Start at the default **8.5 dBm** (the web **TX power** dropdown or `txp:8.5`).
  Each 6 dB roughly halves the range, so 8.5 dBm goes about a third as far as
  19.5 dBm — if you get dropouts at distance, step up to 11, 15 or 19.5 dBm.
- Wi-Fi modem sleep stays **off** (`WiFi.setSleep(false)`): ESP-NOW wants the
  radio awake, and sleeping radios add latency and losses. Power is saved with
  rate + TX power instead.
- The web page syncs `txp?` on connect and the **TX power** dropdown sends
  `txp:<dBm>` to the TX.
- Still hot even at 8.5 dBm with `USB disconnected`? Check the 3.3 V rail and the
  SuperMini's LDO (some clones use a tiny LDO), and make sure nothing else on 3V3
  is drawing current. On USB, 100 mA+ makes the LDO warm by design.

## Honest limits

- In the collective profile ArduPilot is in Stabilize: the TX holds **throttle**,
  not altitude. It drifts as the pack sags; trim with the stick. Real hands-off
  hold only happens in the loiter profile (FC in Loiter).
