/* BlockA/slave.ino
   Slave Arduino for robotic arm / conveyor
   - Waits for a trigger signal on TRIGGER_PIN (from Master)
   - Runs servo/motor sequence
*/

#include <Servo.h>

Servo s1, s2, s3;

const int TRIGGER_PIN = 7;   // input from master (digital)
const int IN1 = 4;           // motor driver input 1
const int IN2 = 8;           // motor driver input 2
const int MOTOR_ENABLE = 5;  // optional: PWM enable pin if using (connect to EN of L298N)

void setup() {
  Serial.begin(9600);
  s1.attach(9, 600, 2300);
  s2.attach(10, 600, 2300);
  s3.attach(11, 600, 2300);

  pinMode(TRIGGER_PIN, INPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(MOTOR_ENABLE, OUTPUT);

  // initial positions
  s1.write(0);
  s2.write(150);
  s3.write(0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  analogWrite(MOTOR_ENABLE, 0);
  Serial.println("Slave ready.");
}

void loop() {
  int trig = digitalRead(TRIGGER_PIN);
  if (trig == HIGH) {
    Serial.println("Trigger received. Running issuance routine.");
    runIssuanceRoutine();
    // wait a little to avoid repeated triggers (master sends a pulse)
    delay(500);
  }
  // optional small delay to free CPU
  delay(20);
}

void runIssuanceRoutine() {
  // start conveyor forward
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  analogWrite(MOTOR_ENABLE, 200); // set motor speed (0-255)
  delay(1000);

  s2.write(50); delay(2000);
  s1.write(60); delay(3000);
  s1.write(120); delay(2000);
  s2.write(70); delay(2000);
  s2.write(90); delay(2000);
  s3.write(80); delay(3000);
  s3.write(150); delay(3000);
  s3.write(0); delay(3000);
  s2.write(80); delay(1200);
  s1.write(0); delay(2000);
  s2.write(130);

  // stop conveyor
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  analogWrite(MOTOR_ENABLE, 0);

  Serial.println("Issuance routine finished.");
}
