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

## What the simulator can't show

- Wokwi has only basic analog simulation, so I build voltage dividers in Falstad and later on a breadboard.
- Heat, loose connections and wiring mistakes only show up on real parts.
