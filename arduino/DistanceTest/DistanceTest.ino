int lightThreshold = 350;
void setup() {
  pinMode(9, OUTPUT);
  pinMode(10, INPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
    readSerialCommands();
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
  if (atDesk && lightRaw < lightThreshold) {
    digitalWrite(LED_BUILTIN, HIGH);
  } else {
    digitalWrite(LED_BUILTIN, LOW);
  }
}
void applyLightCommand(const String& command) {
  if (!command.startsWith("L=")) return;

  String digits = command.substring(2);
  if (digits.length() == 0 || digits.length() > 4) return;

  for (char c : digits) {
    if (c < '0' || c > '9') return;
  }

  int newThreshold = digits.toInt();
  if (newThreshold <= 1023) {
    lightThreshold = newThreshold;
  }
}
void readSerialCommands() {
  static String command;

  while (Serial.available() > 0) {
    char c = Serial.read();

    if (c == '\n' || c == '\r') {
      applyLightCommand(command);
      command = "";
    } else if (command.length() < 7) {
      command += c;
    }
  }
}
