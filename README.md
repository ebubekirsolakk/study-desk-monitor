# study-desk-monitor
A student can use this Arduino desk monitor to check the light level at their study desk and see how far they are from the sensor. When the student is close to the desk and the light level is low, an LED lights up and the dashboard reminds them to turn on their desk lamp.

## Tier 2 features

I added a joystick so I can switch modes while sitting at my desk. Moving it left selects Break mode. Moving it right selects Study mode. When I release the joystick, the selected mode stays active.

In Study mode, the LED turns on when I am close to the desk and the light level is below the warning threshold. In Break mode, the LED stays off. On the Settings page, I can adjust both the light threshold and the distance limit. Node-RED sends these settings to the Arduino over USB.

![Wiring diagram with the joystick](docs/wiring-diagram-tier2.png)

## Tier 1 checklist

- [x] The monitor helps a student notice when their desk is too dark while they are sitting there.
- [x] A photoresistor measures light, and an ultrasonic sensor measures distance.
- [x] The built-in LED turns on when the distance is below 60 cm and the raw light reading is below 350.
- [x] The Arduino sends both readings to Node-RED over USB.
- [x] Node-RED checks the format of each message and ignores malformed messages.
- [x] The dashboard shows live light and distance readings, a light gauge and a light history chart.
- [x] Node-RED calculates the average and minimum of the last 10 light readings.
- [x] The dashboard warns the student when the desk is occupied and too dark.
- [x] The dashboard shows the raw light reading and its percentage. The conversion is explained below.
- [x] The Arduino sketch uses separate functions for the distance measurement and the warning LED, with comments explaining the logic.

## Tier 2 checklist

- [x] Three input components: a photoresistor, an ultrasonic sensor and a joystick.
- [x] A joystick is used as an additional input component that was not used in class.
- [x] Two-way communication between Arduino and Node-RED through two dashboard controls.
- [x] Adjustable light and distance thresholds from the Settings page.
- [x] Moving average and warning event counter for richer live statistics.
- [x] A reset button to reset the warning counter.
- [x] Two dashboard pages: Study Desk Monitor and Settings & Statistics.
- [x] Custom HTML/CSS styling using a template node.
- [x] Study and Break modes controlled by the joystick.

## How the light reading works

The Arduino reads the light sensor on pin A0 and gives a raw value between 0 and 1023. The dashboard divides this value by 1023, multiplies it by 100 and rounds the result. For example, a raw reading of 252 appears as 25%. A higher percentage means more light is reaching the sensor.

## Serial communication

The Arduino and Node-RED communicate over USB at 9600 baud.

Arduino sends messages such as:

- `light=447, distance=60.5 cm`
- `mode=study`
- `mode=break`

Node-RED uses regular expressions to validate sensor readings and ignores invalid messages.

The dashboard sends commands back to the Arduino:

- `L=350` sets the light warning threshold.
- `D=60` sets the desk distance threshold.

The Arduino validates these commands before applying the new settings.

## Live statistics

Node-RED calculates three live statistics:

- **Moving average:** The average of the last 10 light readings shows the general light level at the desk and reduces the effect of brief shadows.
- **Minimum:** The lowest value of the last 10 readings helps the student notice short drops in light.
- **Warning counter:** Counts how many times a new low-light warning occurs during Study mode. This helps the student understand how often their study environment becomes too dark.

The Reset statistics button clears the warning counter and the stored light readings.
  
## First light sensor test

I connected a photoresistor and a 10 kΩ resistor to my Arduino Uno and read the values on pin A0.

| Test condition | Reading |
|---|---|
| Sensor covered by my hand | 100–200 |
| Normal room light | 300–400 |
| Phone flashlight | 700–800 |

## Process and reflection

My plan was to test the sensors separately, then connect them to a live dashboard. I started by testing the light sensor with my hand and my phone flashlight. Later, I added the distance sensor so the system could tell when someone was at the desk.

At first, the reading stayed at 1023 even when I covered the sensor. I found that the ground wire was in row 15 instead of row 16. After I moved it, the readings changed with the light.

On my laptop, sensor readings arrived in batches with Node.js 26. The Arduino Serial Monitor showed regular readings. Running the same Node-RED flow with Node.js 24 fixed the delay. I start it with npx --yes --package=node@24 -c "node-red".

If I built this again, I would leave more space around the light sensor so I could cover it during tests without moving the wires.

## Tools I used

I used the Arduino IDE to write and test the sketch, Node-RED to build the dashboard, and Tinkercad to draw the wiring diagram. I used ChatGPT for step-by-step explanations, troubleshooting and help writing the README in English.

## How to run the project

1. Connect the Arduino Uno to the laptop with the USB cable.
2. Open `arduino/DistanceTest/DistanceTest.ino` in the Arduino IDE. Select Arduino Uno and the correct port. On my laptop, the port is `COM3`. Upload the sketch and close the Serial Monitor so Node-RED can use the port.
3. On my laptop, I start Node-RED with Node.js 24 by running `npx --yes --package=node@24 -c "node-red"` in a terminal.
4. Open `http://127.0.0.1:1880` in a browser. For a first-time setup, install `node-red-node-serialport` and `@flowfuse/node-red-dashboard` from Manage palette, then import `node-red/flows.json`.
5. Check that the serial input uses the Arduino port at 9600 baud, then click Deploy.
6. Open the dashboard. Cover the light sensor with your hand and check that the light percentage drops. Move your hand in front of the ultrasonic sensor and check that the distance changes.
7. Move the joystick to the left to activate Break mode or to the right to activate Study mode.
8. Open the Settings page and adjust the light threshold and distance limit using the sliders.
9. In Study mode, cover the light sensor while sitting close to the desk to test the LED and dashboard warning. Switch to Break mode and check that the LED turns off.
10. Check the warning counter and use the reset button to reset it.
