void setup() {
  
  Serial.begin(115200);
  pinMode(26, OUTPUT);
  
  
}

void loop() {
   digitalWrite(26, HIGH);
   delay(150);
   digitalWrite(26, LOW);
   delay(150);
   digitalWrite(26, HIGH);
   delay(150);
   digitalWrite(26, LOW);
   delay(550);
}
