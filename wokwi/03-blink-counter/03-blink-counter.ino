int count=0;


void setup() {

  Serial.begin(115200);
  pinMode(26, OUTPUT);


}

void loop() {
   count=count+1;
   digitalWrite(26, HIGH);
   Serial.println(count);
   delay(1000);
   digitalWrite(26, LOW);
   delay(1000);
}
