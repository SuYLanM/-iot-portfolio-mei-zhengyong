/*
 * DC MOTOR
 */
 
int mot1 = 6;

void setup() {                
  pinMode(mot1, OUTPUT);
}

void loop() {
  digitalWrite(mot1, HIGH);
  delay(100);
  digitalWrite(mot1, LOW);
  delay(2000);  
}
