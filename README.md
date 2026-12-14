# ESP8266 LED Interface

Two small IoT projects on a D1 mini (ESP8266), using only 4 LEDs and no sensors. Both are controlled from a web page that the board serves over your Wi-Fi.

| Project | What it does |
|---|---|
| [Study Timer](StudyTimer/README.md) | A 25-minute study and 5-minute break timer. The LEDs show how much study time is left. |
| [Weather Light](WeatherLight/README.md) | Shows the current temperature and warns you to take an umbrella. You can change city from your phone. |

## Hardware

- D1 mini and USB data cable
- 4 LEDs and 4 resistors (220–330 Ω)
- Breadboard and jumper wires

Both projects use the same wiring: LEDs on D1, D2, D5 and D6, each through a resistor to GND.

## Getting started

Choose a project, open its folder and follow its README. Enter your Wi-Fi name and password in the sketch before uploading.

The board holds one sketch at a time, so uploading one project replaces the other.
