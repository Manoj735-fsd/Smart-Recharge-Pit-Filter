# Smart Recharge Pit Filter

This repository contains two parts of the project:

- `index.html`: interactive concept dashboard for the recharge pit.
- [`wokwi/`](wokwi/README.md): Arduino Uno circuit and code for the local sensor-alert prototype.

The Wokwi demo uses three potentiometers as adjustable stand-ins for rain intensity, pit water level, and filtered-water turbidity. It shows green/amber/red status and sounds a buzzer for the overflow or cleaning alarm. The physical filter layers (mesh, sand, gravel, and pebbles) are part of the real pit design and are not simulated by the Arduino circuit.

To run the circuit in Wokwi, follow the steps in [wokwi/README.md](wokwi/README.md).
