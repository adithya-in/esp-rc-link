# esp-rc-link

**A DIY RC transmitter/receiver built from cheap ESP dev boards** — ESP32‑C3 TX →
ESP‑NOW → ESP8266 RX → single‑wire PPM that an old APM 2.8 / ArduPilot flight
controller can decode.

![C3 Joystick Configurator](docs/images/configurator.png)

A DIY RC link built from cheap ESP dev boards, replacing a normal RC
transmitter/receiver pair:

- **Transmitter:** ESP32‑C3 SuperMini — reads two analog joysticks + two toggle
  switches, maps them to 6 RC channels, and sends them over **ESP‑NOW**.
  Two TX firmwares share the same hardware, pins and packet:
  `c3_tx_rc` (classic) and [`c3_tx_dji`](docs/DJI_STYLE_TX.md) — a DJI‑style
  self‑centring transmitter with virtual collective throttle, TX‑side arming and
  flight‑mode selection, pairing directly with the same RX.
- **Receiver:** ESP8266 D1 mini — receives the packet and emits a **single‑wire
  PPM (CPPM) sum signal** that an old flight controller (APM 2.8 / ArduPilot)
  can decode.

![System architecture](docs/images/architecture.svg)

## Why this is interesting

The tricky part is the PPM format. The APM2's ATmega2560 decoder does **not**
measure pulse widths — it measures the **period between rising edges** and uses
that as the channel value. The canonical **ArduPPM / 3DR PPM encoder** therefore
emits each channel as `400 µs gap + (value − 400) µs pulse`, so that
`period == channel value` (1000–2000 µs), followed by a long (>4 ms) sync period.
Getting this exactly right (polarity + structure) is what makes the APM decode
the stream instead of showing all‑zero channels. See
[`docs/PPM_FORMAT.md`](docs/PPM_FORMAT.md).

![PPM waveform](docs/images/ppm_waveform.svg)

## Hardware

| Role | Board | Notes |
|------|-------|-------|
| TX   | ESP32‑C3 SuperMini | 2× analog joystick (VRx/VRy), 2× toggles |
| RX   | WeMos D1 mini (ESP8266) | PPM out on `D2 / GPIO4`, link LED `D7 / GPIO13` |

### TX pin map (ESP32‑C3)

| Function | GPIO | SuperMini label |
|----------|------|-----------------|
| J1 X     | 0    | J1.X |
| J1 Y     | 1    | J1.Y |
| J2 X     | 3    | J2.X |
| J2 Y     | 4    | J2.Y |
| SW1      | 5    | SW1 (INPUT_PULLUP) |
| SW2      | 6    | SW2 (INPUT_PULLUP) |

Full board header layout, joystick wiring, strapping-pin rules and the LED
(GPIO8) used by `c3_tx_dji`: [`docs/TX_PINOUT.md`](docs/TX_PINOUT.md).

### RX pin map (ESP8266 D1 mini)

See [`docs/RECEIVER_PINOUT.md`](docs/RECEIVER_PINOUT.md). PPM signal → `D2 (GPIO4)`.

### Wiring to the flight controller (APM 2.x)

![Wiring diagram](docs/images/wiring.svg)

- `D2 (GPIO4)` → FC **Input 1** signal pin (PPM).
- `GND` → FC **GND** (common ground — required).
- `5V/VIN` → BEC 5 V (optional).
- Place a **jumper across the signal pins of RC Inputs 2 and 3** — the APM2
  requires this to accept an external PPM sum on Input 1.

> **Level tip:** the ESP outputs 3.3 V logic; the APM2 AVR input expects ~5 V.
> It usually works at 3.3 V, but if the FC still shows zero channels after the
> format is correct, add a 5 V buffer / level shifter on the PPM line.

## Firmware

```
firmware/
├── c3_tx_rc/               ESP32-C3 transmitter (ESP-NOW sender)
├── c3_tx_dji/              ESP32-C3 DJI-style self-centring TX (same RX, same packet)
├── esp8266_rx_ppm/         ESP8266 receiver (ESP-NOW -> PPM)
├── esp8266_ppm_loopback/   self-test: generate PPM on D2, read back on D5
├── c3_axis_probe/          TX diagnostic: raw ADC + mV per axis
├── ppm_reader_esp32/       ESP32 PPM decoder (standalone verifier)
└── esp32cam_livefeed/      AI-Thinker ESP32-CAM MJPEG live feed (optional)
```

### Toolchain

```sh
# cores
arduino-cli core install esp32:esp32        # tested with 2.0.17
arduino-cli core install esp8266:esp8266    # tested with 3.1.1
```

### Build & flash the transmitter

```sh
arduino-cli compile --fqbn "esp32:esp32:esp32c3:CDCOnBoot=cdc" firmware/c3_tx_rc
arduino-cli upload  -p /dev/cu.usbmodem1101 \
  --fqbn "esp32:esp32:esp32c3:CDCOnBoot=cdc" firmware/c3_tx_rc
```

> If upload fails with *"No serial data received"* (the running sketch floods
> USB‑CDC), put the C3 in download mode: hold **BOOT**, tap **RESET**, release
> **BOOT**. Tap RESET once after flashing.

### DJI‑style self‑centring TX (`c3_tx_dji`)

For spring‑centred sticks: the TX forces throttle low while disarmed, arms with
**SW2** (or the DJI **CSC** corner gesture), then either holds a **virtual
collective** (SW1 down → Stabilize) or maps centre to 1500 for **Loiter**
(SW1 up → `FLTMODE4`). Channel map is fixed AETR + mode (CH5) + arm (CH6). It
emits exactly the same `RcPacket` on channel 1, so it works with the RX above
with no changes. Full details, FC parameters and failsafe behaviour:
[`docs/DJI_STYLE_TX.md`](docs/DJI_STYLE_TX.md).

```sh
arduino-cli compile --fqbn "esp32:esp32:esp32c3:CDCOnBoot=cdc" firmware/c3_tx_dji
arduino-cli upload  -p /dev/cu.usbmodem1101 \
  --fqbn "esp32:esp32:esp32c3:CDCOnBoot=cdc" firmware/c3_tx_dji
```

Quick reference:

| | |
|---|---|
| Channels | CH1 roll · CH2 pitch · CH3 throttle · CH4 yaw · CH5 mode · CH6 arm — default stick map `axis: 2,1,0,3` = roll←J2.X, pitch←J1.Y, throttle←J1.X, yaw←J2.Y (change with `axis:` or the web **stick map** selects) |
| Wi-Fi AP | SSID **BLIP-TX**, pass `blip1234` → open **http://192.168.4.1** (monitor + calibration page served from the TX, no USB needed); `ap:0` turns it off |
| SW1 open | Loiter profile: CH5 1500 (`FLTMODE4`), centre = 1500 |
| SW1 closed | Collective profile: CH5 2000 (`FLTMODE6`), centre holds, stick slews 400 µs/s |
| SW2 press / CSC | toggle arm (switch style: CH6 2000 armed → `RC6_OPTION=41`; rudder style for old APM2: TX sends the yaw stick command itself) |
| RX failsafe | mode 1000 → `FLTMODE1` (set RTL); `arm:rudder` lets RTL act, `arm:switch` disarms |
| Serial | `arm?`, `arm:switch`, `arm:rudder`, `rxmac?`, `rxmac:AA:BB:CC:DD:EE:FF`, `centres?` — log format still works in the web configurator |

### Build & flash the receiver

```sh
arduino-cli compile --fqbn "esp8266:esp8266:nodemcuv2" firmware/esp8266_rx_ppm
arduino-cli upload  -p /dev/cu.usbserial-XXXX \
  --fqbn "esp8266:esp8266:nodemcuv2" firmware/esp8266_rx_ppm
```

### Verify the receiver's PPM (loopback)

Jumper **D2 → D5**, flash `firmware/esp8266_ppm_loopback`, and open the serial
monitor at 115200. You should see the measured periods equal the test values:

```
frame=30 period=20042us ch=6 : 1006 1206 1406 1606 1806 2006
```

That is exactly what the APM2 reads as channel values (1000…2000 + a few µs).

## FPV camera (optional)

An **AI-Thinker ESP32-CAM** module was tested alongside the RC link as a
standalone live feed. It boots into AP mode (`ESP32-CAM` / `12345678`) and
serves MJPEG at `http://192.168.4.1/stream`.

```sh
arduino-cli compile \
  --fqbn "esp32:esp32:esp32:PSRAM=enabled,PartitionScheme=custom,FlashMode=dio" \
  firmware/esp32cam_livefeed
```

Note that the camera's Wi-Fi and the ESP-NOW link share the 2.4 GHz band, so
running both reduces range and adds latency. See
[`docs/FPV_CAMERA.md`](docs/FPV_CAMERA.md) for wiring, endpoints, flashing and
caveats.

## Configurator (Web Serial)

`configurator/index.html` is a browser UI (Chrome/Edge) that talks to the TX
over **Web Serial**: live channel bars, stick↔channel mapping labels, and
calibration. Serve it locally:

```sh
python3 -m http.server 8123 --directory configurator
# open http://localhost:8123/
```

### DJI monitor — see what the RX receives

Open `http://localhost:8123/dji_monitor.html` (or click **DJI monitor →** in the
configurator header). It shows the six PPM channels as the RX emits them, the
18‑byte ESP‑NOW frame with its CRC, and how ArduPilot reads them — flight mode
decoded from CH5 (Loiter / Stabilize / RTL‑failsafe), CH6 arm switch, CH3
throttle semantics and the link state — plus a 15 s timeline of CH3/CH5/CH6.

- **No hardware needed:** it boots in a simulator of `c3_tx_dji` (same state
  machine: drag the stick pads, click SW1/SW2, press **CSC arm gesture**). It
  auto‑arms once in the Loiter profile so you can watch CH3 ramp `1000 → 1500`
  and the FC view say "centre → hold altitude". Click SW2 to disarm, close SW1
  (collective profile), re‑arm and push the throttle stick up/down to watch the
  virtual collective hold and slew.
- **Live over USB:** press **Connect TX/RX** and pick the TX (`usbmodem…`, `c3_tx_dji`)
  or the RX (`usbserial…`) port. The RX view also shows `link=OK/LOST` and the
  failsafe values (`1500,1500,1500,1500,1000,1000`) when the link drops.
- **Live over Wi-Fi (no cable):** join Wi-Fi **BLIP-TX** (password `blip1234`)
  and open **http://192.168.4.1** — the TX serves this same page from flash and
  the page auto-connects over its HTTP API (`/api/status`, `/api/cmd`). From an
  http page you can also click **Wi-Fi TX** to reach `http://192.168.4.1`.
- **Stick map:** four dropdowns (roll / pitch / throttle / yaw ← J1.X · J1.Y ·
  J2.X · J2.Y) — default `roll=J2.X, pitch=J1.Y, throttle=J1.X, yaw=J2.Y`
  ("swap throttle with yaw, rudder with pitch"); live TX sends `axis:r,p,t,y`
  (saved in NVS), the simulator applies the same map locally.
- **Calibrate tab:** with the TX connected, set the **centre** point (sticks at
  rest → `cal:c`) and capture the **far points** (both sticks in full circles →
  `cal:f` … `cal:done`, auto-finishes after 15 s). The table fills live with
  min / max / pos-span / neg-span per axis and ticks ✓ when both sides moved at
  least 150 counts. Results are saved in the TX's NVS (`cal` key) and used for
  the channel mapping; **Reset to defaults** restores 900 / 1200 spans and
  re-centres. See `docs/DJI_STYLE_TX.md` § Stick calibration.
- **Invert axes:** four **invert axis** buttons (J1.X · J1.Y · J2.X · J2.Y)
  under the sticks flip a backwards axis in one click — in live mode they send
  `inv:0,1,0,0` to the TX (saved in NVS), in the simulator they toggle locally.
  The page syncs `cal?` + `inv?` automatically on connect and shows a warning
  banner if the TX firmware is too old to know these commands.

Chrome/Edge desktop only (Web Serial).

## Troubleshooting

| Symptom | Cause / fix |
|---------|-------------|
| FC shows **all channels 0** | PPM format/polarity must match ArduPPM (fixed here); check Input 2↔3 jumper, common GND, and 3.3 V→5 V level |
| RX `link=LOST` | TX unplugged / out of range / wrong ESP‑NOW channel |
| `good=0` + `txcb FAIL` | ESP‑NOW version mismatch (v1.0 vs v2.0) — pin esp32 core 2.0.17 |
| RX crash‑loops | ESP8266 core 3.1.2 Wi‑Fi regression — use 3.1.1 |
| Sluggish stick response | 50 Hz PPM + `kAvg=8` ADC averaging in the TX; lower `kAvg` |

## License

MIT — see [`LICENSE`](LICENSE).
