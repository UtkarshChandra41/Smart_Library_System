/* BlockB/BlockB.ino
   Person counter with automatic gate servo and display (TM1637)
   - Edge detection used to avoid multiple counts while sensor is high
*/

#include <Servo.h>
#include <TM1637Display.h>

#define IN_PIN 11
#define OUT_PIN 10
#define RELAY_PIN 12  // used to control lights/power (active depends on wiring)
#define SERVO_PIN 9
#define LED_PIN 13

#define CLK 4
#define DIO 3

TM1637Display display(CLK, DIO);
Servo gateServo;

volatile int countPeople = 0;
int prevInState = LOW;
int prevOutState = LOW;
unsigned long lastDebounceTimeIn = 0;
unsigned long lastDebounceTimeOut = 0;
const unsigned long debounceDelay = 200; // ms

void setup() {
  Serial.begin(9600);
  pinMode(IN_PIN, INPUT);
  pinMode(OUT_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  gateServo.attach(SERVO_PIN);
  gateServo.write(90); // closed

  display.setBrightness(7);
  display.showNumberDec(countPeople);
  Serial.println("Person counter ready.");
}

void loop() {
  int inState = digitalRead(IN_PIN);
  int outState = digitalRead(OUT_PIN);

  // simple debounce + edge detection for IN
  if (inState != prevInState && (millis() - lastDebounceTimeIn) > debounceDelay) {
    lastDebounceTimeIn = millis();
    if (inState == HIGH) {
      personEntered();
    }
    prevInState = inState;
  }

  // debounce + edge detection for OUT
  if (outState != prevOutState && (millis() - lastDebounceTimeOut) > debounceDelay) {
    lastDebounceTimeOut = millis();
    if (outState == HIGH) {
      personExited();
    }
    prevOutState = outState;
  }

  // control relay depending on count (example: turn OFF power when count==0)
  if (countPeople <= 0) {
    digitalWrite(RELAY_PIN, LOW); // adjust logic active HIGH/LOW depending on relay
  } else {
    digitalWrite(RELAY_PIN, HIGH);
  }

  delay(50);
}

void personEntered() {
  countPeople++;
  if (countPeople < 0) countPeople = 0;
  Serial.print("Person In Room: ");
  Serial.println(countPeople);
  gateServo.write(180); // open
  delay(1500);
  gateServo.write(90); // close
  display.showNumberDec(countPeople);
}

void personExited() {
  countPeople--;
  if (countPeople < 0) countPeople = 0;
  Serial.print("Person In Room: ");
  Serial.println(countPeople);
  gateServo.write(0); // open outward
  delay(1500);
  gateServo.write(90);
  display.showNumberDec(countPeople);
}
