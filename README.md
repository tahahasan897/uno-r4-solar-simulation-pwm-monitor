# Arduino UNO R4 WiFi Simulated Solar PWM Monitor

A beginner-friendly electronics project that uses an **Arduino UNO R4 WiFi** to simulate changing sunlight, generate a **PWM (Pulse-Width Modulation)** signal, measure that signal back in real time, and display the results on an **I2C LCD1602** screen[cite: 5].

## What This Project Is About

When you build solar-powered projects, sunlight rarely stays constant—clouds pass by, angles shift, and available power rises and falls. Before wiring up a real solar panel, this circuit lets you **simulate changing sunlight with a potentiometer (knob)** and see how a microcontroller controls and measures a chopped power signal:

- **Simulated Solar Input (Potentiometer):** Turning the knob acts like clouds covering or uncovering a solar panel. The Arduino reads that position as a number from `0` to `1023`.
- **PWM Output (LED + Resistor):** The Arduino scales the knob reading to `0–255` and sends a PWM signal out of **pin D9** to brighten or dim an LED. Instead of lowering voltage smoothly like a battery, PWM switches ON and OFF rapidly (around 490 Hz).
- **Signal Sensing & Readout (LCD1602):** A sense wire taps the PWM line into **pin D2** so the Arduino can measure the pulse widths, calculate **duty cycle (%)** and **frequency (Hz)**, and draw a 16-character bar graph on the LCD[cite: 5].

## Hardware & Parts Needed

- **Arduino UNO R4 WiFi** (from your SunFounder kit)[cite: 5]
- **Solderless breadboard** and jumper wires[cite: 5]
- **LCD1602 with I2C backpack** (typically address `0x27` or `0x3F`)[cite: 5]
- **Potentiometer** (knob)[cite: 5]
- **LED** + **current-limiting resistor**[cite: 5]

## Wiring & Pin Map

Based on the current schematic:

| Component | Pin / Connection | Arduino UNO R4 WiFi |
| :--- | :--- | :--- |
| **Potentiometer** | Outer pins / Wiper | `5V`, `GND`, and **A0** (`POT_PIN`) |
| **PWM Output & LED** | Anode (via D9) / Cathode (via resistor) | **D9** (`PWM_OUT_PIN`) and `GND` |
| **PWM Sense Tap** | Jumper from PWM/LED node | **D2** (`PWM_SENSE_PIN`) |
| **LCD1602 (I2C)** | `VCC`, `GND`, `SDA`, `SCL` | `5V`, `GND`, **A4** (`SDA`), **A5** (`SCL`) |

## How the Code Works

1. **Reads the knob:** `analogRead(POT_PIN)` checks the potentiometer position (`0–1023`).
2. **Maps to PWM:** `map(rawVal, 0, 1023, 0, 255)` converts that range into an 8-bit duty-cycle value for `analogWrite(PWM_OUT_PIN, pwmVal)`.
3. **Handles flat signals:** At `0` (`0%` duty) or `255` (`100%` duty), the signal stays flat instead of toggling, so the sketch reports `0%` or `100%` directly instead of waiting for a pulse edge.
4. **Measures pulses:** For values in between, `pulseIn()` measures how long the signal stays `HIGH` (`tHigh`) and `LOW` (`tLow`) in microseconds to calculate:
   - **Duty cycle:** `(tHigh * 100.0f) / period` (percentage of each cycle spent ON)
   - **Frequency:** `1000000.0f / period` (cycles per second in Hz)
5. **Updates the display:** Line 1 prints `D:` percentage and frequency (or `FLAT`), and Line 2 draws a `#` / `-` bar meter.

## Media Placeholders

- **Schematic:** [media/schematic-placeholder.md](media/schematic-placeholder.md) *(save your `Simulated PWM panel.jpg` image in `media/` and link it here when ready)*[cite: 5]
- **Demo Video:** [media/demo-video-placeholder.md](media/demo-video-placeholder.md) *(add a recording link or release video once captured)*

## Project Roadmap

- [x] **Stage 1 (Current):** Simulated solar PWM control, LED feedback, and LCD1602 duty/frequency readout[cite: 5]
- [ ] **Stage 2 (Next):** S8050 NPN transistor power switch charging a 100 µF electrolytic capacitor
- [ ] **Stage 3:** Live OLED graphing + relay control for a DC fan/motor
