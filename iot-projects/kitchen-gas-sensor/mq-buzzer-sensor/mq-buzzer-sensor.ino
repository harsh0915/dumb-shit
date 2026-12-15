int BPIN = 12;
int MQ2PIN = 13;

void setup() {
  Serial.begin(9600);

  pinMode(BPIN, OUTPUT);
  pinMode(MQ2PIN, INPUT);
}

void loop() {
  int state = digitalRead(D7);
  if (state == LOW) {
    tone(BPIN, 400);
    delay(500);

    noTone(BPIN);
    delay(500);
  } else
    noTone(BPIN);
}