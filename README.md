# embedded-from-zero

My public learning log for embedded systems, built from first principles: electronics fundamentals first, then C and microcontrollers, then edge AI.

## How I work

- **Predict, simulate, explain.** I calculate every result on paper first, check it in a simulator (Falstad now, real parts on a breadboard later) and explain any gap.
- **Units on every line.** Every calculation carries its units and ends with a dimensional check.
- **Gates, not dates.** Each phase ends with a test, and I move on only after passing it.
- **My own code.** AI is my tutor and reviewer; it doesn't write my code.

## Log

| # | Exercise | Calculated | Simulated (Falstad) | Why the gap | Proof |
| --- | --- | --- | --- | --- | --- |
| 1 | Divider from 5 V, R1 = R2 = 10 kΩ, then a 10 kΩ load across R2 | Vout 2.5 V unloaded, 1.67 V loaded | R1: 333 µA, 3.333 V, so Vout = 1.667 V | Matches. The load in parallel with R2 halves the bottom resistance, so Vout sags. | [screenshot](proof/day01-divider-loading-falstad.png) |
| 2 | Series resistor for a red LED at about 5 mA from a 3.3 V pin | 260 Ω → 270 Ω (E12) → 4.8 mA, assuming Vf = 2.0 V | 5.81 mA | Falstad's LED drops 1.73 V, not 2.0 V, so the resistor sees more voltage. Take Vf from the datasheet of the actual LED. | [screenshot](proof/day01-led-270ohm-falstad.png) |

Screenshots live in [`proof/`](proof/).

## Roadmap

**Foundations (current)**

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
