# Small builds in Wokwi

Short ESP32 exercises in the [Wokwi](https://wokwi.com) simulator. Each one adds at most one or two new ideas, and together they lead to [Battery Guard](../README.md#what-im-building).

For every build I write down what I expect before I press run, compare it with what happens, and explain the difference.

## 0. Serial hello

Code: [`00-serial-hello.ino`](00-serial-hello/00-serial-hello.ino). I started from Wokwi's ESP32 starter sketch, moved the print line from `setup` to `loop`, added a second line and chose the delay.

**Predicted:** 3 prints in the first 10 seconds with `delay(3000)`.  
**Happened:** 4 prints, at 0, 3, 6 and 9 s.  
**Why:** the board prints first and waits after, so the first print comes at 0 s. I had missed that one.

Two more things I learned:

- There is no pause between the two print lines. Lines run one after another, and the board waits only at the `delay` line.
- When I commented out `Serial.begin`, my text disappeared although `loop` was still running. The board was working, but its serial connection to the computer was never opened.

## 1. Blink

My first circuit: an ESP32 turning an LED on and off. It's basic, but it's the first time my code controls something outside the board.

![ESP32 pin 26 connected through a 220 ohm resistor to a glowing LED, and back to GND](01-blink/circuit.png)

Code: [`01-blink.ino`](01-blink/01-blink.ino) · [Open it in Wokwi](https://wokwi.com/projects/484820589096049665)

**What it does:** the LED stays on for 3 seconds, then off for 5 seconds, and repeats.

**Wiring:** pin 26 → 220 Ω resistor → LED → GND.

**Why 220 Ω:** a red LED takes about 1.7 V, so 3.3 V − 1.7 V = 1.6 V is left for the resistor. 1.6 V ÷ 220 Ω = 7.27 mA, which is safe for the LED. I did this for a red LED and changed the colour in the simulator later.

**Predicted:** on for 1 second, then off. That was my first version.  
**Happened:** the LED never seemed to turn off.  
**Why:** I had a delay after `HIGH` but none after `LOW`. The LED did turn off, but the loop started again right away and turned it back on, too fast to see. I added a second delay and it blinked.

Two more things I learned:

- The 3V3 pin can't blink an LED, because it always gives 3.3 V. A numbered pin like 26 can, because the code can switch it between 3.3 V and 0 V.
- I removed a semicolon on purpose to see the error. It gave me the line number and what was missing, so now I know how to read one.

## 2. Heartbeat

The same circuit as Blink, with a new pattern: two quick blinks, then a rest, like a heart at about 60 beats a minute. Many devices use an LED like this to show that the program is still running.

Code: [`02-heartbeat.ino`](02-heartbeat/02-heartbeat.ino)

**Goal:** 60 beats a minute. 60,000 ms ÷ 60 = 1000 ms for one full beat.  
**Happened:** my first version took 4500 ms per beat, about 13 beats a minute.  
**Why:** one beat is the sum of all four delays, and the rest is one of them. Here is how I got there:

| On, off, on, rest (ms) | One beat | Beats per minute | What it looked like |
| --- | --- | --- | --- |
| 500, 500, 500, 3000 | 4500 ms | 13 | Right pattern, far too slow |
| 250, 250, 250, 3000 | 3750 ms | 16 | Quicker blinks, same long rest |
| 250, 250, 250, 1000 | 1750 ms | 34 | Better, but I had set the rest to 1000 ms, not the whole beat |
| 250, 250, 250, 250 | 1000 ms | 60 | Right speed, but it looked like a plain blink |
| 150, 150, 150, 500 | 950 ms | 63 | Clear heartbeat, but 50 ms short |
| 150, 150, 150, 550 | 1000 ms | 60 | Two quick blinks, then a clear rest |

**What I learned:** the total sets the speed, and how I split it sets the pattern. I picked 150 ms for the quick steps, so the rest is 1000 − 3 × 150 = 550 ms.

## 3. Blink counter

The same circuit again, but now the board remembers something: it counts its own blinks and prints the number each time the LED turns on.

![ESP32 simulation at 7.67 seconds: the LED is off and the serial output shows 1, 2, 3, 4](03-blink-counter/simulation.png)

Code: [`03-blink-counter.ino`](03-blink-counter/03-blink-counter.ino)

**What it does:** the LED is on for 1 second and off for 1 second. One pass of `loop` is one blink, so the count goes up by one every 2 seconds.  
**Happened:** it worked on the first run. The numbers come at 0, 2, 4 and 6 s, so at 7.67 s the last number is 4 and the LED is off, as the picture shows.

Before writing it, I worked out where the variable has to go:

| Where `int count = 0;` is | What gets printed | Why |
| --- | --- | --- |
| Above `setup`, outside `loop` | 1, 2, 3, 4 | It is created once, so it keeps its value from one pass to the next. |
| First line inside `loop` | 1, 1, 1, 1 | It is created again at 0 in every pass, so the old count is lost. |

**What I learned:** `count = count + 1` isn't an equation. It takes the number out, adds 1 and puts it back. After a reset the count starts from 1 again, because it's kept in RAM. The program stays, because it's in flash.

## 4. Traffic light

One board, three LEDs: green for 5 seconds, yellow for 2, red for 5, then green again.

![ESP32 simulation at 13.18 seconds: three LEDs with their own resistors, and only the green one is lit](04-traffic-light/simulation.png)

Code: [`04-traffic-light.ino`](04-traffic-light/04-traffic-light.ino)

**Wiring:** green on pin 26, yellow on pin 27, red on pin 14. Each LED has its own 220 Ω resistor, and all three share one GND.

**Goal:** one light on at every moment.  
**Happened:** my first version had a dark second after every colour.  
**Why:** I had kept a delay after every `LOW`, as in Blink. The board waited there while all three LEDs were off. I removed those three delays, so the next light turns on as soon as the last one goes off.

**Check:** one round is 5 + 2 + 5 = 12 s. The picture is at 13.18 s, which is 1.18 s into the second round, so green should be on. It is.

Two more things I learned:

- I named the pins with `const int`. Moving the red wire to another pin used to mean changing three lines. Now it's one.
- In Blink, a missing delay after `LOW` was a bug, because the same LED turned on again at once. Here a different LED comes next, so green stays off for 7 s: the yellow and red delays together.

## What the simulator can't show

- Wokwi has only basic analog simulation, so I build voltage dividers in Falstad and later on a breadboard.
- Heat, loose connections and wiring mistakes only show up on real parts.
