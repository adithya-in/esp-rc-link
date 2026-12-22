# ESP32-C3 SuperMini — TX pinout (`c3_tx_rc` and `c3_tx_dji`)

Both transmitter sketches use the **same pins**. The board silkscreen prints the
GPIO numbers directly (`0`–`10`, `20`, `21`), so there is nothing to translate.

```
                 USB-C  (top of the board, component side up)
              ┌───────────────────┐
   5V  ───────┤ ●               ● ├─────── 5    (SW1  profile switch)
   G   ───────┤ ●               ● ├─────── 6    (SW2  arm toggle)
   3.3 ───────┤ ●               ● ├─────── 7
   4   ───────┤ ●               ● ├─────── 8    onboard LED (active low)
   3   ───────┤ ●               ● ├─────── 9    BOOT button
   2   ───────┤ ●               ● ├─────── 10
   1   ───────┤ ●               ● ├─────── 20   (UART0 RX, free)
   0   ───────┤ ●               ● ├─────── 21   (UART0 TX, free)
              └───────────────────┘
```

Header rows on the common V1601 SuperMini (top to bottom, from the USB end):
left `5V G 3.3 4 3 2 1 0`, right `5 6 7 8 9 10 20 21`. The SuperMini is not an
official Espressif board — clones vary in row order and LED colour, so wire by
the **printed label**, not by position.

## Signal map

| Function | GPIO | Label | ADC | Connect to | Notes |
|---|---|---|---|---|---|
| J1.X — yaw (left stick X) | **0** | `0` | ADC1_CH0 | left joystick VRx | |
| J1.Y — throttle (left stick Y) | **1** | `1` | ADC1_CH1 | left joystick VRy | spring-centred stick |
| J2.X — roll (right stick X) | **3** | `3` | ADC1_CH3 | right joystick VRx | |
| J2.Y — pitch (right stick Y) | **4** | `4` | ADC1_CH4 | right joystick VRy | |
| SW1 — profile / mode switch | **5** | `5` | — | switch to GND | `c3_tx_dji`: open = loiter (CH5 1500), closed = collective (CH5 2000). `c3_tx_rc`: CH5 = 1000/2000 |
| SW2 — arm toggle | **6** | `6` | — | button or toggle to GND | `c3_tx_dji`: each press edge toggles arm. `c3_tx_rc`: CH6 = 1000/2000 |
| Status LED | **8** | `8` | — | onboard LED, active LOW | `c3_tx_dji`: slow blink = disarmed, fast = arming/wait-centre, solid = armed live |
| USB D− / D+ | 18 / 19 | — | — | USB-C connector | not on the headers; console at 115200 |
| UART0 RX / TX | 20 / 21 | `20` `21` | — | — | unused, free for sensors |
| BOOT button | 9 | `9` | — | onboard button | hold at reset → download mode |
| — | **2** | `2` | ADC1_CH2 | leave unconnected | strapping pin (keep HIGH at boot) |
| — | 7, 10 | `7` `10` | — | free | — |
| Power | — | `5V` `G` `3.3` | — | 5 V in / GND / 3.3 V out | |

## Wiring

**Joystick module** (KY-023 or any 3-wire thumbstick, 2 per TX):

| Joystick pin | SuperMini |
|---|---|
| VCC | **3.3** (never 5V — the ADC is 3.3 V) |
| GND | **G** |
| VRx | GPIO0 (left stick) / GPIO3 (right stick) |
| VRy | GPIO1 (left stick) / GPIO4 (right stick) |
| SW (stick click) | not used |

**Switches** — one side to the GPIO, the other to **G**. The internal pull-up is
enabled in firmware, so no external resistors are needed.

**LED** — the onboard LED on GPIO8 is used (active low). GPIO8 is also a
strapping pin, but the LED is wired to 3.3 V, so it keeps the pin high at reset.

## Pin rules that matter

- **All four analog inputs are on ADC1** (GPIO0, 1, 3, 4). ADC2 does not work
  while Wi-Fi / ESP-NOW is running, and the C3 has only one ADC2 channel anyway
  (GPIO5, used here as a digital input).
- **GPIO2, GPIO8, GPIO9 are strapping pins** — nothing may hold them low at
  boot. GPIO2 is left free; GPIO8 carries the LED to 3.3 V; GPIO9 is the BOOT
  button.
- **3.3 V logic only** on every GPIO.
- **Keep both sticks centred while powering up** — the sketch calibrates the
  centre from 32 samples at start-up (`centres?` prints the values).
- If an axis reads backwards, flip its bit in `kInv[4]` at the top of
  `c3_tx_dji.ino` (or swap the joystick's VCC/GND wires).
