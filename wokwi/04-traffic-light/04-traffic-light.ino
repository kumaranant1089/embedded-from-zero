const int green=26;
const int yellow=27;
const int red=14;
void setup() {

  Serial.begin(115200);
  pinMode(green, OUTPUT);
  pinMode(yellow,OUTPUT);
  pinMode(red,OUTPUT);


}

void loop() {

   digitalWrite(green, HIGH);
   delay(5000);
   digitalWrite(green, LOW);

   digitalWrite(yellow,HIGH);
   delay(2000);
   digitalWrite(yellow,LOW);

   digitalWrite(red,HIGH);
   delay(5000);
   digitalWrite(red,LOW);

}
