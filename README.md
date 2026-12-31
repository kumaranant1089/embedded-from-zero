# embedded-from-zero

My public learning log for embedded systems, built from first principles: electronics fundamentals and small ESP32 projects, side by side.

## About me

I'm Anant Kumar, a final-year Electronics and Communication Engineering student at Delhi Technological University, graduating in 2027. I want to build the hardware and firmware inside drones, electric vehicles and robots. Drones are my favourite.

In my fifth semester I was part of a team that designed a 2.4 GHz microstrip patch antenna on FR-4. We simulated it in ANSYS HFSS, fabricated it in-house and tested it on a Keysight FieldFox VNA.

### Why embedded

For years I heard people tell me which path to take, but I never knew what I actually wanted. Then a scene from *Kingdom of Heaven* stuck with me: King Baldwin says that when you stand before God, you can't say you did something because others told you to. My path is my responsibility.

So I chose embedded systems, because I genuinely like building things. In my second semester we built Arduino projects in a course, and I loved it, but I let it go. Now I'm coming back to it, starting from the basics.

I don't just want a job. I want to become an engineer I can honestly call capable.

## What I'm building

**Battery Guard:** a board that measures a battery's voltage, current and temperature, and switches the load off when something is unsafe. Drones and electric vehicles need the same kind of protection. I'm at the start: my first ESP32 sketches, in the [Wokwi simulator](wokwi/).

## How I work

- **Predict, simulate, explain.** I calculate every result on paper first, check it in a simulator (Falstad for circuits, Wokwi for ESP32 code, real parts on a breadboard later) and explain any gap.
- **Units on every line.** Every calculation carries its units and ends with a dimensional check.
- **Gates, not dates.** Each phase ends with a test, and I move on only after passing it.
- **My own code.** I write the sketches myself, and I note where I started from a template.

## Log

### Firmware

| # | Exercise | Predicted | Happened | Why the gap | Code |
| --- | --- | --- | --- | --- | --- |
| 0 | Print two lines, then `delay(3000)`, in `loop` | 3 prints in 10 s | 4 prints, at 0, 3, 6 and 9 s | The board prints before it waits, so the first print comes at 0 s. | [sketch](wokwi/00-serial-hello/00-serial-hello.ino) |
| 1 | Blink an LED on pin 26 through a 220 Ω resistor | On for 1 s, then off | Looked always on | No delay after `LOW`, so the loop turned it back on too fast to see. A second delay fixed it. | [sketch](wokwi/01-blink/01-blink.ino), [notes and photo](wokwi/README.md#1-blink) |
| 2 | Heartbeat: two quick blinks, then a rest | Target: 60 beats a minute | First version ran at about 13 | One beat is the sum of all four delays, including the rest. Mine added up to 4500 ms instead of 1000 ms. | [sketch](wokwi/02-heartbeat/02-heartbeat.ino), [notes](wokwi/README.md#2-heartbeat) |
| 3 | Blink counter: count every blink and print it | 1, 2, 3, 4, one number per blink | Matched: 4 on screen at 7.67 s, LED off | No gap. The count is created outside `loop`, so it isn't reset to 0 in every pass. | [sketch](wokwi/03-blink-counter/03-blink-counter.ino), [notes and picture](wokwi/README.md#3-blink-counter) |
| 4 | Traffic light: green 5 s, yellow 2 s, red 5 s | Target: one light on at every moment | First version went dark for 1 s after each colour | I had kept a delay after every `LOW`, and all three LEDs were off while the board waited. Removing those delays fixed it. | [sketch](wokwi/04-traffic-light/04-traffic-light.ino), [notes and picture](wokwi/README.md#4-traffic-light) |

### Circuits

| # | Exercise | Calculated | Simulated (Falstad) | Why the gap | Proof |
| --- | --- | --- | --- | --- | --- |
| 1 | Divider from 5 V, R1 = R2 = 10 kΩ, then a 10 kΩ load across R2 | Vout 2.5 V unloaded, 1.67 V loaded | R1: 333 µA, 3.333 V, so Vout = 1.667 V | Matches. The load in parallel with R2 halves the bottom resistance, so Vout sags. | [screenshot](proof/day01-divider-loading-falstad.png) |
| 2 | Series resistor for a red LED at about 5 mA from a 3.3 V pin | 260 Ω → 270 Ω (E12) → 4.8 mA, assuming Vf = 2.0 V | 5.81 mA | Falstad's LED drops 1.73 V, not 2.0 V, so the resistor sees more voltage. Take Vf from the datasheet of the actual LED. | [screenshot](proof/day01-led-270ohm-falstad.png) |

Screenshots live in [`proof/`](proof/).
