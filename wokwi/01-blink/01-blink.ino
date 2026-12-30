void setup() {
  
  Serial.begin(115200);
  pinMode(26, OUTPUT);
  
  
}

void loop() {
   digitalWrite(26, HIGH);
   delay(3000);
   digitalWrite(26, LOW);
   delay(5000);
}
