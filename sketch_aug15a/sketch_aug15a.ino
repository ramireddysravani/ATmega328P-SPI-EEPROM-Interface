void setup() {
  Serial.begin(9600);
  delay(1000);
  Serial.println("UART TEST SUCCESS");
}

void loop() {
  Serial.println("ATMEGA IS RUNNING");
  delay(1000);
}