# embedded-from-zero

My public learning log for embedded systems, built from first principles. I study electronics fundamentals and build small ESP32 projects side by side; edge AI comes later.

**Now:** ratio and proportion on the theory side, first ESP32 sketches in the [Wokwi simulator](wokwi/) on the build side.

## How I work

- **Predict, simulate, explain.** I calculate every result on paper first, check it in a simulator (Falstad for circuits, Wokwi for ESP32 code, real parts on a breadboard later) and explain any gap.
- **Units on every line.** Every calculation carries its units and ends with a dimensional check.
- **Gates, not dates.** Each phase ends with a test, and I move on only after passing it.
- **My own code.** AI is my tutor and reviewer; it doesn't write my code.

## The project: Battery Guard

A board that measures a battery's voltage, current and temperature, switches the load off when something is unsafe, and shows the readings on a phone. Drones and electric vehicles need the same kind of protection. I'm building it in seven steps:

| # | Step | Where | Status |
| --- | --- | --- | --- |
| 1 | Press counter that counts every press exactly once | Wokwi | In progress |
| 2 | Voltage meter | Wokwi and Falstad | Planned |
| 3 | Fan switch with three speeds | Real parts | Planned |
| 4 | Real battery meter | Breadboard | Planned |
| 5 | Guard logic: cut the load on a fault | Breadboard | Planned |
| 6 | My own PCB | KiCad | Planned |
| 7 | Phone dashboard over Wi-Fi | ESP32 | Planned |

On the way there I do a set of 28 small exercises. Their list and my notes are in [`wokwi/`](wokwi/).

## Log

### Firmware

| # | Exercise | Predicted | Happened | Why the gap | Code |
| --- | --- | --- | --- | --- | --- |
| 0 | Print two lines, then `delay(3000)`, in `loop` | 3 prints in 10 s | 4 prints, at 0, 3, 6 and 9 s | The board prints before it waits, so the first print comes at 0 s. | [sketch](wokwi/00-serial-hello/00-serial-hello.ino) |

### Circuits

| # | Exercise | Calculated | Simulated (Falstad) | Why the gap | Proof |
| --- | --- | --- | --- | --- | --- |
| 1 | Divider from 5 V, R1 = R2 = 10 kΩ, then a 10 kΩ load across R2 | Vout 2.5 V unloaded, 1.67 V loaded | R1: 333 µA, 3.333 V, so Vout = 1.667 V | Matches. The load in parallel with R2 halves the bottom resistance, so Vout sags. | [screenshot](proof/day01-divider-loading-falstad.png) |
| 2 | Series resistor for a red LED at about 5 mA from a 3.3 V pin | 260 Ω → 270 Ω (E12) → 4.8 mA, assuming Vf = 2.0 V | 5.81 mA | Falstad's LED drops 1.73 V, not 2.0 V, so the resistor sees more voltage. Take Vf from the datasheet of the actual LED. | [screenshot](proof/day01-led-270ohm-falstad.png) |

Screenshots live in [`proof/`](proof/).

## Roadmap

**Foundations (current, alongside the builds)**

1. Engineering maths toolkit: SI prefixes, scientific notation, estimation, dimensional analysis
2. Physics of electricity: charge, field, potential, current, resistance, power
3. DC circuit analysis: KCL and KVL, nodal and mesh, Thevenin and Norton
4. Capacitors, inductors and transients
5. AC and signals: phasors, impedance, RC filters, decibels
6. Semiconductors: PN junction, diodes, BJT, MOSFET, CMOS
7. Analog essentials: op-amps, regulators, batteries, sensors
8. Digital logic, ADC and DAC

**Embedded:** C for embedded systems, microcontroller peripherals (GPIO, timers, interrupts, ADC, DMA), UART, SPI, I2C and CAN, FreeRTOS, schematics and PCB basics, debugging with a scope and logic analyzer.

**Edge AI:** signals and DSP, machine learning basics, TinyML on microcontrollers (quantization, latency, memory and power).

## Why I started

For years I heard people tell me which path to take, but I never knew what I actually wanted. Then a scene from *Kingdom of Heaven* stuck with me: King Baldwin says that when you stand before God, you can't say you did something because others told you to. My path is my responsibility.

So I chose embedded systems, because I genuinely like building things. In my second semester we built Arduino projects in a course, and I loved it, but I let it go. Now I'm coming back to it, starting from the basics.

I don't just want a job. I want to become an engineer I can honestly call capable.
