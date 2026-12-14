Requiments: - Keypad
- LiquidCrystal I2C
CD SDA A4
LCD SCL A5
LCD VCC 5V
LCD GND GND
Keypad rows D9, D8, D7, D6
Keypad columns D5, D4, D3, D2
Buzzer D10
  
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>

// LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Keypad
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {9, 8, 7, 6};
byte colPins[COLS] = {5, 4, 3, 2};

Keypad keypad = Keypad(makeKeymap(keys),
                       rowPins, colPins,
                       ROWS, COLS);

const byte BUZZER = 10;

String secretCode = "";
String enteredCode = "";

byte codeLength = 4;
bool gameStarted = false;

void beep(int duration = 70) {
  tone(BUZZER, 1200, duration);
  delay(duration + 10);
}

void showWelcome() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("PASSWORD GAME");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");
  beep();

  delay(700);

  lcd.clear();
  for (byte i = 0; i < 16; i++) {
    lcd.setCursor(i, 0);
    lcd.write(byte(255));
    delay(45);
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Enter length:");
  lcd.setCursor(0, 1);
  lcd.print("4-10 then #");
}

void generateCode() {
  secretCode = "";

  for (byte i = 0; i < codeLength; i++) {
    secretCode += char('0' + random(10));
  }
}

void startGame() {
  generateCode();
  enteredCode = "";
  gameStarted = true;

  lcd.clear();
  lcd.print("Guess the code");
  lcd.setCursor(0, 1);
  lcd.print("Length: ");
  lcd.print(codeLength);

  delay(1200);
  updateDisplay();
}

void updateDisplay() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Your guess:");

  lcd.setCursor(0, 1);

  for (byte i = 0; i < enteredCode.length(); i++) {
    lcd.print("*");
  }

  for (byte i = enteredCode.length(); i < codeLength; i++) {
    lcd.print("_");
  }
}

void checkGuess() {
  if (enteredCode == secretCode) {
    lcd.clear();
    lcd.print("CORRECT!");
    lcd.setCursor(0, 1);
    lcd.print("You won!");
    beep(250);
    delay(1800);
    gameStarted = false;
    showWelcome();
    return;
  }

  lcd.clear();
  lcd.print("Wrong password");
  lcd.setCursor(0, 1);
  lcd.print("Try again!");
  beep(180);

  delay(1200);
  enteredCode = "";
  updateDisplay();
}

void setup() {
  pinMode(BUZZER, OUTPUT);

  randomSeed(analogRead(A0));

  lcd.init();
  lcd.backlight();

  showWelcome();
}

void loop() {
  char key = keypad.getKey();

  if (key == NO_KEY) return;

  beep(35);

  if (!gameStarted) {
    if (key >= '4' && key <= '9') {
      codeLength = key - '0';
      lcd.setCursor(0, 1);
      lcd.print("Length: ");
      lcd.print(codeLength);
      lcd.print("       ");
    }
    else if (key == 'A') {
      codeLength = 10;
      lcd.setCursor(0, 1);
      lcd.print("Length: 10      ");
    }
    else if (key == '#') {
      startGame();
    }
    return;
  }

  if (key >= '0' && key <= '9') {
    if (enteredCode.length() < codeLength) {
      enteredCode += key;
      updateDisplay();
    }

    if (enteredCode.length() == codeLength) {
      delay(250);
      checkGuess();
    }
  }
  else if (key == '*') {
    enteredCode = "";
    updateDisplay();
  }
}
