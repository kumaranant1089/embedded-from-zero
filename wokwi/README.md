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

## What the simulator can't show

- Wokwi has only basic analog simulation, so I build voltage dividers in Falstad and later on a breadboard.
- Heat, loose connections and wiring mistakes only show up on real parts.
