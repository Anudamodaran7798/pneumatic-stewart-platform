# Pneumatic Stewart Platform

I built a six-cylinder motion platform at Hofstra and tested bang-bang position control on **one double-acting cylinder**. The challenge was getting the rod to stop near the target without switching direction every time the sensor reading changed slightly.

[Arduino Uno sketch](FestoCylinder/FestoCylinder.ino) · [Bench photos](https://anu-kumarakurup-robotics.mortyyy.chatgpt.site/#project-stewart) · [Setup drawing (PDF)](cylinder-setup.pdf) · [Parts list](components.csv)

<a href="cylinder-setup.pdf"><img src="cylinder-setup.png" alt="Two valve assemblies connect the air supply to opposite ends of one cylinder. Each has its own electronics module." width="720"></a>

*Single-cylinder setup from slide 7 of my senior design presentation. The [drawing PDF](cylinder-setup.pdf) includes the position sensor label.*

## How the controller decides

I used a voltage divider to scale the Hall sensor’s 0–10 V signal to 0–5 V. The Arduino compared the position reading with the target and switched the proportional valves on or off. A small band around the target let the rod hold position.

Open [FestoCylinder.ino](FestoCylinder/FestoCylinder.ino) on its own. This reconstruction reads A0 and prints the ADC reading and requested action at 115200 baud. It sends no valve commands.

| Example reading | Request | Bottom port | Top port |
| --- | --- | --- | --- |
| 1–503 | Extend | Fill | Vent |
| 504–520 | Hold | Close | Close |
| 521–1022 | Retract | Vent | Fill |

The example assumes readings increase as the rod extends. It uses a target of 512 counts, a deadband of ±8 and flags 0 or 1023 as a sensor fault. The original pin numbers and deadband are unconfirmed.

<details>
<summary>Bench sketch and tests</summary>

The separate [bench sketch](bench/FestoCylinderBench/FestoCylinderBench.ino) adds a hold-to-run input, travel limits and a timeout. Its outputs default to off. These checks were added during reconstruction.

The two direction requests require a verified external interface. A steady HIGH on an Uno supplies a 5 V signal. The drawing shows 0–10 V setpoints at the Festo electronics. Never drive the piezo elements directly from the board.

Run the tests from the project root. They simulate all 1,024 readings and check switching, faults and timeouts without connecting a cylinder.

```sh
g++ -std=c++11 tests/example_test.cpp -o /tmp/festo-example && /tmp/festo-example
g++ -std=c++11 tests/controller_test.cpp -o /tmp/festo-monitor && /tmp/festo-monitor
g++ -std=c++11 -DFESTO_BENCH=1 tests/controller_test.cpp -o /tmp/festo-bench && /tmp/festo-bench
```

</details>

[Full platform](preview.jpg) · [Project brief](https://anu-kumarakurup-robotics.mortyyy.chatgpt.site/files/pneumatic-stewart-platform.pdf) · [Optional Python walkthrough](valve_logic.py)
