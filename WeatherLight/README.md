# Wi-Fi Weather Light

A D1 mini (ESP8266) gets weather from the internet and shows it on 4 LEDs. Temperature is live, and the rain warning uses today's forecast.

## LEDs

| LED | Pin | Lights when |
|---|---|---|
| Rain | D1 | Blinks if today's chance of rain is 50% or more |
| Hot | D2 | Current temperature is 32 °C or above |
| Pleasant | D5 | Current temperature is between 26 and 32 °C |
| Cool | D6 | Current temperature is 26 °C or below |
| All 4 blinking | | Weather could not be fetched |

## Parts

- D1 mini and USB data cable
- 4 LEDs
- 4 resistors (220–330 Ω)
- Breadboard and jumper wires

Each LED: pin → resistor → long leg, short leg → GND.

## Setup

1. Install the Arduino IDE.
2. Add this under **Additional boards manager URLs**:
   `https://arduino.esp8266.com/stable/package_esp8266com_index.json`
3. Install **esp8266** from Boards Manager.
4. Select the board **LOLIN(WEMOS) D1 R2 & mini** and its port.
5. Open `WeatherLight.ino` and enter your Wi-Fi name and password.
6. Click **Upload**.

The D1 mini works only with 2.4 GHz Wi-Fi.

## Use

1. Open Serial Monitor at **115200** and press the reset button to see the IP address.
2. On a phone connected to the same Wi-Fi, open `http://<IP address>`.
3. The page shows the city, current temperature, today's high and chance of rain.
4. To change city, type its name and tap **Change city**. The choice is saved after power off.
5. Tap **Refresh** to update at once. Otherwise it updates every 5 minutes.

The starting city is Kuala Lumpur until you choose another.

## Settings

| Setting | Meaning |
|---|---|
| `RAIN_PERCENT` | Rain chance that triggers the umbrella warning |
| `HOT_C` | Hot limit in °C |
| `COOL_C` | Cool limit in °C |

## Weather data

Weather and city search come from [Open-Meteo](https://open-meteo.com), free for non-commercial use with no account. The city name and its coordinates are sent to this service. Readings may differ slightly from other weather apps.
