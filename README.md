# study-desk-monitor
A student can use this Arduino desk monitor to check the light level at their study desk and see how far they are from the sensor. When the student is close to the desk and the light level is low, an LED lights up and the dashboard reminds them to turn on their desk lamp.

## Tier 1 checklist

- [x] The monitor helps a student notice when their desk is too dark while they are sitting there.
- [x] A photoresistor measures light, and an ultrasonic sensor measures distance.
- [x] The built-in LED turns on when the distance is below 60 cm and the raw light reading is below 250.
- [x] The Arduino sends both readings to Node-RED over USB.
- [x] Node-RED checks the format of each message and ignores malformed messages.
- [x] The dashboard shows live light and distance readings, a light gauge and a light history chart.
- [x] Node-RED calculates the average and minimum of the last 10 light readings.
- [x] The dashboard warns the student when the desk is occupied and too dark.
- [x] The dashboard shows the raw light reading and its percentage. The conversion is explained below.
- [x] The Arduino sketch uses separate functions for the distance measurement and the warning LED, with comments explaining the logic.

## How the light reading works

The Arduino reads the light sensor on pin A0 and gives a raw value between 0 and 1023. The dashboard divides this value by 1023, multiplies it by 100 and rounds the result. For example, a raw reading of 252 appears as 25%. A higher percentage means more light is reaching the sensor.

## Live statistics

Node-RED uses the last 10 light readings to calculate two statistics:

- The average shows the general light level at the desk. A brief shadow has less effect on the average than on a single reading.
- The minimum shows the lowest light level during those 10 readings. It helps the student notice a short drop in light, even after the room gets brighter again.
  
## First light sensor test

I connected a photoresistor and a 10 kΩ resistor to my Arduino Uno and read the values on pin A0.

| Test condition | Reading |
|---|---|
| Sensor covered by my hand | 100–200 |
| Normal room light | 300–400 |
| Phone flashlight | 700–800 |

At first, the reading stayed at 1023 even when I covered the sensor. I found that the ground wire was in row 15 instead of row 16. After I moved it, the readings changed with the light.

On my laptop, sensor readings arrived in batches with Node.js 26. The Arduino Serial Monitor showed regular readings. Running the same Node-RED flow with Node.js 24 fixed the delay. I start it with npx --yes --package=node@24 -c "node-red".
