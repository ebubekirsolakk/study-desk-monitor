# study-desk-monitor
An Arduino project that monitors light and distance at a study desk.
## First light sensor test

I connected a photoresistor and a 10 kΩ resistor to my Arduino Uno and read the values on pin A0.

| Test condition | Reading |
|---|---|
| Sensor covered by my hand | 100–200 |
| Normal room light | 300–400 |
| Phone flashlight | 700–800 |

At first, the reading stayed at 1023 even when I covered the sensor. I found that the ground wire was in row 15 instead of row 16. After I moved it, the readings changed with the light.

On my laptop, sensor readings arrived in batches with Node.js 26. The Arduino Serial Monitor showed regular readings. Running the same Node-RED flow with Node.js 24 fixed the delay. I start it with npx --yes --package=node@24 -c "node-red".
