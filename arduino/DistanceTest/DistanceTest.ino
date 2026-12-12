void setup() {
  pinMode(9, OUTPUT);
  pinMode(10, INPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  unsigned long echoTime = readEchoTime();
  int lightRaw = analogRead(A0);
  Serial.print("light=");
  Serial.print(lightRaw);
  Serial.print(", distance=");
  if (echoTime > 0) {
    Serial.print(echoTime / 58.0, 1);
    Serial.println(" cm");
  } else {
    Serial.println("No echo");
  }
  updateWarningLed(lightRaw, echoTime);
  delay(500);  
}
unsigned long readEchoTime() {
  // A 10-microsecond pulse starts the distance measurement.
  digitalWrite(9, HIGH);
  delayMicroseconds(10);
  digitalWrite(9, LOW);

  return pulseIn(10, HIGH, 30000);
}
void updateWarningLed(int lightRaw, unsigned long echoTime) {
  // A zero echo time means the sensor received no echo.
  bool atDesk = echoTime > 0 && (echoTime / 58.0) < 60;

  // Covered readings were 100–200 and normal desk readings were 400–450.
  if (atDesk && lightRaw < 350) {
    digitalWrite(LED_BUILTIN, HIGH);
  } else {
    digitalWrite(LED_BUILTIN, LOW);
  }
}
