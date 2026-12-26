#include <Servo.h>

Servo lservo; 
Servo mservo;
Servo hservo; 

#define lower A0  
#define middle A1 
#define hand A2   

int last_l = -1;
int last_m = -1;
int last_h = -1;
int readSmooth(int pin) {
  analogRead(pin);
  delayMicroseconds(150);
  long sum = 0;
  for (int i = 0; i < 8; i++) {
    sum += analogRead(pin);
    delayMicroseconds(100);
  }
  return sum / 8;
}
void moveClean(Servo &s, int pin, int target, int &lastAngle) {
  if (lastAngle == -1) {
    lastAngle = target;
    return;
  }
  if (abs(target - lastAngle) >= 3) {
    s.attach(pin);
    s.write(target);
    delay(45);
    s.detach(); 
    lastAngle = target;
  }
}

void setup() {
  Serial.begin(9600);
}

void loop() {
  int lval = readSmooth(lower);
  int mval = readSmooth(middle);
  int hval = readSmooth(hand);

  int l = map(lval, 0, 1023, 10, 85);   
  int m = map(mval, 0, 1023, 95, 170);  
  int h = map(hval, 0, 1023, 30, 150);  

  moveClean(lservo, 2, l, last_l);
  moveClean(mservo, 3, m, last_m);
  moveClean(hservo, 4, h, last_h);

  delay(20);
}