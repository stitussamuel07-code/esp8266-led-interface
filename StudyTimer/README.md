# Wi-Fi Study Timer

A study timer on a D1 mini (ESP8266). You start it from your phone's browser, and 4 LEDs show how much time is left.

## How it works

| Stage | Length | LEDs |
|---|---|---|
| Study | 25 minutes | All 4 on, then one turns off after each quarter of the time |
| Break | 5 minutes | All 4 blink |
| Done | | All off |

## Parts

- D1 mini and USB data cable
- 4 LEDs
- 4 resistors (220–330 Ω)
- Breadboard and jumper wires

## Wiring

| LED | Pin |
|---|---|
| 1 | D1 |
| 2 | D2 |
| 3 | D5 |
| 4 | D6 |

Each LED: pin → resistor → long leg, short leg → GND.

## Setup

1. Install the Arduino IDE.
2. Add this under **Additional boards manager URLs**:
   `https://arduino.esp8266.com/stable/package_esp8266com_index.json`
3. Install **esp8266** from Boards Manager.
4. Select the board **LOLIN(WEMOS) D1 R2 & mini** and its port.
5. Open `StudyTimer.ino` and enter your Wi-Fi name and password.
6. Click **Upload**.

The D1 mini works only with 2.4 GHz Wi-Fi.

## Use

1. Open Serial Monitor at **115200** and press the reset button to see the IP address.
2. On a phone connected to the same Wi-Fi, open `http://<IP address>`.
3. Tap **Start study** or **Stop**.

## Settings

Change these near the top of the sketch.

| Setting | Meaning |
|---|---|
| `STUDY_MIN` | Study length in minutes |
| `BREAK_MIN` | Break length in minutes |
| `MINUTE_MS` | Length of one "minute" in milliseconds. Use `60000` for real time, and a smaller value such as `1000` for testing |
