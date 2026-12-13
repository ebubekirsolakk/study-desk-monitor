int lightThreshold = 350;
int deskDistanceCm = 60;
bool studyMode = true;
void setup() {
  pinMode(9, OUTPUT);
  pinMode(10, INPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  readSerialCommands();
    int joystickX = analogRead(A1);

if (joystickX < 200) {
  studyMode = false;
} else if (joystickX > 800) {
  studyMode = true;
}

Serial.println(studyMode ? "mode=study" : "mode=break");
Serial.println(analogRead(A1));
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
  bool atDesk = echoTime > 0 && (echoTime / 58.0) < deskDistanceCm;

  // Covered readings were 100–200 and normal desk readings were 400–450.
  if (studyMode && atDesk && lightRaw < lightThreshold) {
    digitalWrite(LED_BUILTIN, HIGH);
  } else {
    digitalWrite(LED_BUILTIN, LOW);
  }
}
void applyThresholdCommand(const String& command) {
  bool isLight = command.startsWith("L=");
bool isDistance = command.startsWith("D=");
if (!isLight && !isDistance) return;

  String digits = command.substring(2);
  if (digits.length() == 0 || digits.length() > 4) return;

  for (char c : digits) {
    if (c < '0' || c > '9') return;
  }

   int newThreshold = digits.toInt();

  if (isLight && newThreshold <= 1023) {
    lightThreshold = newThreshold;
  } else if (isDistance && newThreshold >= 10 && newThreshold <= 150) {
    deskDistanceCm = newThreshold;
  }
}
void readSerialCommands() {
  static String command;

  while (Serial.available() > 0) {
    char c = Serial.read();

    if (c == '\n' || c == '\r') {
      applyThresholdCommand(command);
      command = "";
    } else if (command.length() < 7) {
      command += c;
    }
  }
}
