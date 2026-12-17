# Pneumatic Stewart Platform

I built a six-cylinder platform at Hofstra and tested position control on **one double-acting cylinder**. The question was how to stop near the target without constantly reversing the valves.

[Arduino Uno sketch](FestoCylinder/FestoCylinder.ino) · [Bench photos](https://anu-kumarakurup-robotics.mortyyy.chatgpt.site/#project-stewart) · [Setup drawing (PDF)](cylinder-setup.pdf) · [Parts list](components.csv)

<a href="cylinder-setup.pdf"><img src="cylinder-setup.png" alt="Two valve assemblies connect the air supply to opposite ends of one cylinder. Each has its own electronics module." width="720"></a>

*From slide 7 of my senior design presentation. The PDF includes the position sensor label. The two assemblies provide four air paths in total.*

## How the cylinder moves

I used a voltage divider to scale the Hall sensor’s 0–10 V feedback to 0–5 V. The Arduino compared the reading with the target and selected a direction. The valves are proportional, but the test used on/off commands.

| Target minus position | Bottom port | Top port |
| --- | --- | --- |
| Above the band | Fill | Vent |
| Within the band | Close | Close |
| Below the band | Vent | Fill |

[PositionControl.h](FestoCylinder/PositionControl.h) implements that decision. The reconstructed sketch assumes the reading rises with extension. Its example target is 512 ADC counts with a hold band of 504–520. These are example settings. The original pin assignments and deadband are unknown.

## Inspect the controller

Open `FestoCylinder/FestoCylinder.ino` with its header in the same folder. The default build reads A0 and prints the reading, error and request at 115200 baud. **Motion outputs are disabled.** The optional bench code represents two logical direction requests. It requires a verified external interface, travel limits and a hold-to-run input. A sustained HIGH on a 5 V Uno is a 5 V command. Never drive the piezo elements directly from the board.

Run the [simulated I/O tests](tests/controller_test.cpp) from the repository root. They check all 1,024 possible readings, direction changes, sensor faults and timeout behavior.

```sh
g++ -std=c++11 tests/controller_test.cpp -o /tmp/festo-monitor && /tmp/festo-monitor
g++ -std=c++11 -DFESTO_BENCH=1 tests/controller_test.cpp -o /tmp/festo-bench && /tmp/festo-bench
```

[Full platform](preview.jpg) · [Project brief](https://anu-kumarakurup-robotics.mortyyy.chatgpt.site/files/pneumatic-stewart-platform.pdf) · [Optional Python walkthrough](valve_logic.py)
