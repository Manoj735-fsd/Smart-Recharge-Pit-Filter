# Arduino Uno / Wokwi prototype

This folder contains an Arduino Uno demo for the Smart Recharge Pit Filter concept. It follows the field visit document: monitor rain, pit water level, and filtered-water turbidity; show normal/watch/alarm with three LEDs; sound the buzzer when the pit may overflow or the filter needs cleaning.

## Start in Wokwi

1. Open a new Arduino Uno project at https://wokwi.com/arduino/new.
2. Copy `sketch.ino` into the sketch editor.
3. Replace the contents of `diagram.json` with the file in this folder.
4. Start the simulation and adjust the three potentiometers.

## Potentiometers as simulated sensors

Wokwi does not include the rain and turbidity sensor modules described in the project, so the potentiometers provide adjustable demo readings:

| Control | Uno input | Simulated range |
| --- | --- | --- |
| Rain intensity | A0 | 0-100 mm/h |
| Pit water level | A1 | 0-100% |
| Filtered-water turbidity | A2 | 0-100 NTU |

Each potentiometer's SIG pin goes to its analog input; VCC goes to 5V and GND goes to GND. The Serial Monitor prints all three readings once per second.

## Alerts

- Green LED: normal.
- Amber LED: watch the pit or filter. This turns on when a reading reaches its warning limit or simulated rain is heavy.
- Red LED and buzzer: alarm when water level reaches 80% or turbidity reaches 50 NTU.

The warning limits are demonstration values. Calibrate real sensors against the site and the sensor manufacturer's instructions before relying on alerts. The pots do not simulate actual rain, water depth, or water clarity.

## Physical filter concept

The Wokwi circuit demonstrates the sensing and alert logic. The real pit is a separate physical system: an inlet mesh catches leaves and large debris; sand, gravel, and pebbles provide layered filtration; filtered rainwater then percolates into the ground. Wokwi does not model this water treatment or prove that water is safe.

The prototype is local-only and has no Wi-Fi notifications. The field visit document lists remote alerts and solar power as future improvements.
