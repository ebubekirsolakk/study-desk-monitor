void setup() {
  pinMode(9, OUTPUT);
pinMode(10, INPUT);
pinMode(LED_BUILTIN, OUTPUT);
Serial.begin(9600);// put your setup code here, to run once:

}

void loop() {
  digitalWrite(9, HIGH);
delayMicroseconds(10);
digitalWrite(9, LOW);

unsigned long echoTime = pulseIn(10, HIGH, 30000);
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
bool atDesk = echoTime > 0 && (echoTime / 58.0) < 60;

if (atDesk && lightRaw < 250) {
  digitalWrite(LED_BUILTIN, HIGH);
} else {
  digitalWrite(LED_BUILTIN, LOW);
}
delay(500);// put your main code here, to run repeatedly:

}
