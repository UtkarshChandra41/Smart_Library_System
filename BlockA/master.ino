/* BlockA/master.ino
   Master Arduino for Automatic Book Issue/Return
   - Keypad input for student ID
   - LCD shows result
   - Controls two servos for local actions
   - Sends issue signal to Slave via ISSUE_PIN
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <Servo.h>

#define LED_PIN 13
#define ISSUE_PIN 12  // output to signal slave (connect to slave's trigger pin)

LiquidCrystal_I2C lcd(0x27, 20, 4); // standard 0x27; adjust if needed
Servo myservo1;
Servo myservo2;

#define PASSWORD_LENGTH 9 // 8 chars + null
char Data[PASSWORD_LENGTH];
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {2,3,4,5};
byte colPins[COLS] = {6,7,8,9};

Keypad customKeypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// Hardcoded IDs (from the thesis)
char Master1[PASSWORD_LENGTH] = "21170630"; // Utkarsh
char Master2[PASSWORD_LENGTH] = "21170059"; // Priyansu
char Master3[PASSWORD_LENGTH] = "21170645"; // Saurabh
char Master4[PASSWORD_LENGTH] = "21170121"; // Yash
char Master5[PASSWORD_LENGTH] = "21170000";
char Master6[PASSWORD_LENGTH] = "21170001";
char Master7[PASSWORD_LENGTH] = "00000000"; // special: request book issue on-way

byte data_count = 0;
bool door_waiting = true; // when false, waiting for 'D' to finish

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  myservo1.attach(10, 600, 2300);
  myservo2.attach(11, 600, 2300);

  pinMode(LED_PIN, OUTPUT);
  pinMode(ISSUE_PIN, OUTPUT);
  digitalWrite(ISSUE_PIN, LOW);

  showWelcome();
  clearData();
}

void loop() {
  if (!door_waiting) {
    char k = customKeypad.getKey();
    if (k == 'D') {
      lcd.clear();
      lcd.print("OPERATION COMPLETED");
      delay(1500);
      lcd.clear();
      digitalWrite(LED_PIN, LOW);
      door_waiting = true;
      myservo1.write(90);
      myservo2.write(90);
    }
    return;
  }
  handleInput();
}

void showWelcome() {
  lcd.clear();
  lcd.setCursor(0,1); lcd.print("   WELCOME TO");
  lcd.setCursor(3,2); lcd.print("SMART LIBRARY");
  delay(1500);
  lcd.clear();
  lcd.setCursor(0,0); lcd.print("Enter Your ID:");
}

void handleInput() {
  char key = customKeypad.getKey();
  if (key) {
    if (data_count < PASSWORD_LENGTH - 1) {
      Data[data_count++] = key;
      Data[data_count] = '\0';
      lcd.setCursor(data_count-1, 1);
      lcd.print(key);
      digitalWrite(LED_PIN, HIGH);
    }
  }

  if (data_count == PASSWORD_LENGTH - 1) {
    processID();
    clearData();
  }
}

void processID() {
  lcd.clear();
  if (strcmp(Data, Master1) == 0) {
    showProfile("UTKARSH CHANDRA", "21170630");
  } else if (strcmp(Data, Master2) == 0) {
    showProfile("PRIYANSU KUSHWAHA", "21170059");
  } else if (strcmp(Data, Master3) == 0) {
    showProfile("SAURABH MAURYA", "21170645");
  } else if (strcmp(Data, Master4) == 0) {
    showProfile("YASH VARDHAN SINGH", "21170121");
  } else if (strcmp(Data, Master7) == 0) {
    // special: request book on the way -> signal slave
    lcd.setCursor(0,0); lcd.print("YOU WILL RECEIVE THE");
    lcd.setCursor(6,1); lcd.print("BOOK");
    digitalWrite(ISSUE_PIN, HIGH);    // signal the slave (make sure wiring: master ISSUE_PIN -> slave trigger)
    delay(3000);
    digitalWrite(ISSUE_PIN, LOW);     // short pulse
    lcd.setCursor(4,2); lcd.print("ON THE WAY");
    delay(2000);
    lcd.clear();
    lcd.setCursor(1,1); lcd.print("PRESS D TO EXIT");
    door_waiting = false;
  } else {
    lcd.print("Wrong ID");
    delay(1000);
    lcd.clear();
    lcd.setCursor(0,0); lcd.print("Enter Your ID:");
  }
}

void showProfile(const char* name, const char* id) {
  lcd.clear();
  lcd.setCursor(0,0); lcd.print("NAME:");
  lcd.setCursor(6,0); lcd.print(name);
  lcd.setCursor(0,1); lcd.print("ID: ");
  lcd.setCursor(4,1); lcd.print(id);
  lcd.setCursor(0,2); lcd.print("BRANCH: EC");
  lcd.setCursor(0,3); lcd.print("SEMESTER: 5th");
  door_waiting = false;
}

void clearData() {
  for (byte i = 0; i < PASSWORD_LENGTH; ++i) Data[i] = '\0';
  data_count = 0;
}
