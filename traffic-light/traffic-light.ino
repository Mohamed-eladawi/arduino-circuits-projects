const int A_GREEN = 2;
const int A_YELLOW = 3;
const int A_RED = 4;
const int B_GREEN = 5;
const int B_YELLOW = 6;
const int B_RED = 7;

const unsigned long GREEN_TIME = 5000;
const unsigned long YELLOW_TIME = 2000;
const unsigned long SAFETY_TIME = 1000;

void allOff() {
  digitalWrite(A_GREEN, LOW);
  digitalWrite(A_YELLOW, LOW);
  digitalWrite(A_RED, LOW);
  digitalWrite(B_GREEN, LOW);
  digitalWrite(B_YELLOW, LOW);
  digitalWrite(B_RED, LOW);
}

void allRed() {
  allOff();
  digitalWrite(A_RED, HIGH);
  digitalWrite(B_RED, HIGH);
}

void setup() {
  pinMode(A_GREEN, OUTPUT);
  pinMode(A_YELLOW, OUTPUT);
  pinMode(A_RED, OUTPUT);
  pinMode(B_GREEN, OUTPUT);
  pinMode(B_YELLOW, OUTPUT);
  pinMode(B_RED, OUTPUT);
  allOff();
  delay(100);
}

void loop() {
  // Phase 1: A green, B red
  allRed();
  digitalWrite(A_RED, LOW);
  digitalWrite(A_GREEN, HIGH);
  delay(GREEN_TIME);

  // Phase 2: A yellow, B red
  digitalWrite(A_GREEN, LOW);
  digitalWrite(A_YELLOW, HIGH);
  delay(YELLOW_TIME);

  // Phase 3: both red
  allRed();
  delay(SAFETY_TIME);

  // Phase 4: A red, B green
  digitalWrite(B_RED, LOW);
  digitalWrite(B_GREEN, HIGH);
  delay(GREEN_TIME);

  // Phase 5: A red, B yellow
  digitalWrite(B_GREEN, LOW);
  digitalWrite(B_YELLOW, HIGH);
  delay(YELLOW_TIME);

  // Phase 6: both red
  allRed();
  delay(SAFETY_TIME);
}
