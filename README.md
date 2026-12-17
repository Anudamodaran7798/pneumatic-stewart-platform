# Pneumatic Stewart Platform

Six pneumatic cylinders support the platform. The feedback experiment isolates one cylinder.

**Valve logic + parts list** · Python · CSV

[Project gallery](https://anu-kumarakurup-robotics.mortyyy.chatgpt.site/#project-stewart) · [Project brief (PDF)](https://anu-kumarakurup-robotics.mortyyy.chatgpt.site/files/pneumatic-stewart-platform.pdf)

<img src="preview.jpg" width="640" alt="Six-cylinder assembly">

The platform uses six cylinders. The feedback experiment covered one double-acting cylinder. Each chamber has a supply valve and an exhaust valve. The controller compares a position target with the measured position, reverses direction when the error changes sign, and closes all four valves inside the deadband.

## Explore the controller

Run `python3 valve_logic.py` with Python 3.9 or later. The example prints the branch selected for each sample and the corresponding state of each cylinder port. At a target of 50 and a tolerance of 2, readings from 48 through 52 select hold. Change the sample readings or the tolerance to explore how the band affects switching.

The script is a new, offline reconstruction of the control logic in the Hofstra senior design presentation (2025). The readings are illustrative. The model omits valve timing, friction, air dynamics, and hardware I/O. It does not implement coordinated six-axis control.

`components.csv` lists the parts documented in the presentation. It is a component reference for the prototype.
