/* BlockC/BlockC.ino
   Smart bookshelf & fire alert
   - IR sensors show Present/Absent for slots on 16x2 I2C LCD
   - Flame sensor triggers buzzer + LED + opens emergency servo
   - Uses millis() for non-blocking flame alert timeout
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

LiquidCrystal_I2C lcd(0x27, 16, 2); // adjust if needed
Servo emServo;

const int buzzerPin = 8;
const int ledPin = 12;
const int flamePin = 2; // input from flame sensor
const int lampPin = 10;

// bookshelf IR sensors
const int z1_slot1_ir = 4;
const int z1_slot2_ir = 5;
const int z1_slot3_ir = 6;
const int z2_slot1_ir = 7;

unsigned long flameStartTime = 0;
const unsigned long flameAlertDuration = 30000; // 30s

bool flameActive = false;

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();

  pinMode(buzzerPin, OUTPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(lampPin, OUTPUT);

  pinMode(flamePin, INPUT);
  pinMode(z1_slot1_ir, INPUT);
  pinMode(z1_slot2_ir, INPUT);
  pinMode(z1_slot3_ir, INPUT);
  pinMode(z2_slot1_ir, INPUT);

  emServo.attach(9);
  emServo.write(0); // closed

  lcd.setCursor(0,0); lcd.print("book shelf");
  lcd.setCursor(0,1); lcd.print("display panel");
  delay(1500);
  lcd.clear();
  lcd.setCursor(0,0); lcd.print("A=absent P=present");
  delay(1200);
  lcd.clear();
}

void loop() {
  // bookshelf updates
  updateSlot(z1_slot1_ir, 0, 0); // (pin, col, row)
  updateSlot(z1_slot2_ir, 9, 0);
  updateSlot(z1_slot3_ir, 0, 1);
  updateSlotLamp(z2_slot1_ir, 9, 1);

  // flame detection - sensor logic may be active LOW (module dependent)
  int flameVal = digitalRead(flamePin);
  bool detected = (flameVal == LOW); // if module gives LOW when flame detected; change if opposite

  if (detected && !flameActive) {
    // new flame event
    flameActive = true;
    flameStartTime = millis();
    Serial.println("FLAME DETECTED! Activating alarm.");
    emServo.write(100);         // open emergency exit
    digitalWrite(buzzerPin, HIGH);
    digitalWrite(ledPin, HIGH);
  }

  if (flameActive) {
    // keep alarm active for flameAlertDuration ms
    if (millis() - flameStartTime >= flameAlertDuration) {
      // stop alarm after duration, reset state
      flameActive = false;
      digitalWrite(buzzerPin, LOW);
      digitalWrite(ledPin, LOW);
      emServo.write(0); // close or reset
      Serial.println("Flame alarm timeout -> reset.");
    }
  }

  delay(200);
}

void updateSlot(int pin, int col, int row) {
  int v = digitalRead(pin);
  char c = (v == HIGH) ? 'P' : 'A';
  lcd.setCursor(col, row);
  // print label + status; keep to available width
  if (col == 0 && row == 0) lcd.print("book1-"); else if (col==9 && row==0) lcd.print("book2-");
  else if (col==0 && row==1) lcd.print("book3-");
  lcd.setCursor(col + 6, row); lcd.print(c);
}

void updateSlotLamp(int pin, int col, int row) {
  int v = digitalRead(pin);
  if (v == HIGH) {
    lcd.setCursor(col, row); lcd.print("Lamp-ON ");
    digitalWrite(lampPin, HIGH);
  } else {
    lcd.setCursor(col, row); lcd.print("LampOFF ");
    digitalWrite(lampPin, LOW);
  }
}
