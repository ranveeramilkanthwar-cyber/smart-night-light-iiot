# Smart Night Light IIoT (Arduino Uno)

Modular, resistor-free Dual-LED Smart Night Light for **Arduino Uno** combining:
- **LED 1 (`D9`)**: Automatic Day/Night light controlled by a 3-leg LDR module (`A0`) with hysteresis & debounce (zero flickering).
- **LED 2 (`D10`)**: Motion-triggered light controlled by an HC-SR501 PIR sensor (`D2`) that stays ON for strictly 5 seconds per trigger.
- **Zero-Burn 3V LED Protection**: Enforces `SAFE_3V_PWM = 155` (~2.95V average) in code so bare 3V LEDs run cool without external resistors.
- **Silent Idle Serial**: Logs only on boot and state transitions so the Uno's yellow `TX` LED stays off while idle.

## Project Structure

- `SmartNightLight/config.h` — Pin mapping, 3V PWM safety cap, LDR thresholds, and PIR timing configuration.
- `SmartNightLight/led_controller.h` / `.cpp` — Safe 3V PWM LED driver and 1-second startup check.
- `SmartNightLight/ldr_sensor.h` / `.cpp` — 3-leg LDR day/night detector with hysteresis (`400`/`600`) and `300 ms` debounce.
- `SmartNightLight/pir_sensor.h` / `.cpp` — HC-SR501 motion controller with 5s warm-up, `50 ms` HIGH confirmation, strict 5s shutoff, and stuck-HIGH alert.
- `SmartNightLight/SmartNightLight.ino` — Main Arduino sketch.
- `Arduino Smart Night Light Simulator.pdf` — Reference hardware & design specification.

## Hardware Wiring (Zero External Resistors)

| Component | Pin / Leg | Arduino Uno Pin | Notes |
| :--- | :--- | :--- | :--- |
| **3-Leg LDR Module** | `VCC` / `GND` / `DO (or AO)` | `5V` / `GND` / `A0` | Built-in module resistors protect the board |
| **HC-SR501 PIR Sensor** | `VCC` / `OUT` / `GND` | `5V` / `D2` / `GND` | Middle pin is `OUT` |
| **LED 1 (Day/Night)** | Long (`+`) / Short (`-`) | `~9 (D9)` / `GND` | Protected by `SAFE_3V_PWM = 155` |
| **LED 2 (5s Motion)** | Long (`+`) / Short (`-`) | `~10 (D10)` / `GND` | Protected by `SAFE_3V_PWM = 155` |

> **Warning:** Never connect a bare 3V LED directly to `5V` or raise `SAFE_3V_PWM` above `160`.

## Configuring HC-SR501 for Less Range & Reliable Triggering

The HC-SR501 outputs a digital `HIGH`/`LOW` signal on `D2`, so physical detection distance is set by the onboard orange dials:

1. **Sensitivity (`Sx`) — Less Range:** Turn the `Sx` dial **counter-clockwise (left)** toward minimum to reduce detection distance from ~7m down to ~2–3m. For even shorter desk range (~0.5–1m), place a small paper collar/tape around the sides of the white dome.
2. **Time Delay (`Tx`) — Fast Reset:** Turn the `Tx` dial **fully counter-clockwise (left)** so the sensor drops back to `LOW` in ~3 seconds instead of staying `HIGH` for minutes.
3. **Trigger Jumper:** Set the 3-pin jumper block to `H` (Repeatable Trigger) or `L` as needed; `PirSensor` enforces a strict 5-second ON window and waits for `LOW` before re-arming.

## Build & Upload (`arduino-cli`)

```powershell
arduino-cli compile --fqbn arduino:avr:uno SmartNightLight
arduino-cli upload -p COM4 --fqbn arduino:avr:uno SmartNightLight
```
