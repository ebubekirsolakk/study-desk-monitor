void setup() {
  pinMode(9, OUTPUT);
pinMode(10, INPUT);
Serial.begin(9600);// put your setup code here, to run once:

}

void loop() {
  digitalWrite(9, HIGH);
delayMicroseconds(10);
digitalWrite(9, LOW);

unsigned long echoTime = pulseIn(10, HIGH, 30000);
Serial.print("light=");
Serial.print(analogRead(A0));
Serial.print(", distance=");
if (echoTime > 0) {
  Serial.print(echoTime / 58.0, 1);
  Serial.println(" cm");
} else {
  Serial.println("No echo");
}

delay(500);// put your main code here, to run repeatedly:

}
