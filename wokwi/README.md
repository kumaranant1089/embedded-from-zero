# Small builds in Wokwi

Short ESP32 exercises in the [Wokwi](https://wokwi.com) simulator. Each one adds at most one or two new ideas, and together they lead to [Battery Guard](../README.md#the-project-battery-guard).

For every build I write down what I expect before I press run, compare it with what happens, and explain the difference.

## Done

### 0. Serial hello

Code: [`00-serial-hello.ino`](00-serial-hello/00-serial-hello.ino). I started from Wokwi's ESP32 starter sketch, moved the print line from `setup` to `loop`, added a second line and chose the delay.

**Predicted:** 3 prints in the first 10 seconds with `delay(3000)`.  
**Happened:** 4 prints, at 0, 3, 6 and 9 s.  
**Why:** the board prints first and waits after, so the first print comes at 0 s. I had missed that one.

Two more things I learned:

- There is no pause between the two print lines. Lines run one after another, and the board waits only at the `delay` line.
- When I commented out `Serial.begin`, my text disappeared although `loop` was still running. The board was working, but its serial connection to the computer was never opened.

## Next

**Level 1: LED**

- [ ] 1\. Blink
- [ ] 2\. Heartbeat LED: two quick blinks, then a pause
- [ ] 3\. Blink counter
- [ ] 4\. Traffic light with three LEDs

**Level 2: Button**

- [ ] 5\. Print the state of a button
- [ ] 6\. Button controls an LED
- [ ] 7\. Arming switch: the LED turns on only when both buttons are pressed
- [ ] 8\. Press counter, first version
- [ ] 9\. One press, one count (edge detection)
- [ ] 10\. Power button: one press on, next press off
- [ ] 11\. Two LEDs at different speeds without `delay`
- [ ] 12\. Press counter that ignores contact bounce

**Level 3: Analog input**

- [ ] 13\. Read a potentiometer
- [ ] 14\. Knob controls LED brightness (PWM)
- [ ] 15\. Convert the reading to volts
- [ ] 16\. Average ten readings
- [ ] 17\. Put the reading in my own function
- [ ] 18\. Battery voltage meter

**Level 4: Protection logic**

- [ ] 19\. Over-temperature alarm
- [ ] 20\. Alarm with hysteresis
- [ ] 21\. OK, warning and fault states
- [ ] 22\. Knob controls a servo
- [ ] 23\. Readings on an OLED display (I2C)
- [ ] 24\. Read one MPU6050 register from the datasheet, without a library
- [ ] 25\. Emergency stop with an interrupt
- [ ] 26\. Mini Battery Guard: everything above together

**Level 5: Tasks and Wi-Fi**

- [ ] 27\. Two FreeRTOS tasks
- [ ] 28\. Send a reading over Wi-Fi

## What the simulator can't show

- Wokwi has only basic analog simulation, so I build voltage dividers in Falstad and later on a breadboard.
- Heat, loose connections and wiring mistakes only show up on real parts.
