#include <LiquidCrystal.h>

//LCD mapping
LiquidCrystal lcd(7, 8, 12, 11, 10, 9);

// Buttons
const int coin1 = 2;
const int coin2 = 3;
const int coin5 = 4;
const int coin10 = 5;

// LED
const int ledPin = 6;

// Variables
int balance = 0;
const int price = 13;

// Edge detection
bool prev1 = HIGH, prev2 = HIGH, prev5 = HIGH, prev10 = HIGH;

void setup() {
  lcd.begin(16, 2);

  pinMode(coin1, INPUT_PULLUP);
  pinMode(coin2, INPUT_PULLUP);
  pinMode(coin5, INPUT_PULLUP);
  pinMode(coin10, INPUT_PULLUP);

  pinMode(ledPin, OUTPUT);

  lcd.print("Price: ");
  lcd.print(price);
  delay(2000);
  lcd.clear();
}

void loop() {

  //BUTTON EDGE DETECTION 
  bool curr1 = digitalRead(coin1);
  bool curr2 = digitalRead(coin2);
  bool curr5 = digitalRead(coin5);
  bool curr10 = digitalRead(coin10);

  if (prev1 == HIGH && curr1 == LOW) balance += 1;
  if (prev2 == HIGH && curr2 == LOW) balance += 2;
  if (prev5 == HIGH && curr5 == LOW) balance += 5;
  if (prev10 == HIGH && curr10 == LOW) balance += 10;

  prev1 = curr1;
  prev2 = curr2;
  prev5 = curr5;
  prev10 = curr10;

  //INPUT PHASE
  if (balance < price) {
    lcd.setCursor(0, 0);
    lcd.print("Enter Coins   ");

    lcd.setCursor(0, 1);
    lcd.print("Need: ");
    lcd.print(price - balance);
    lcd.print("   ");
  }

  //DISPENSE PHASE
  else {
    int change = balance - price;

    // Show change first 
    lcd.clear();
    lcd.print("Change: ");
    lcd.print(change);
    delay(2000);

    dispenseChange(change);

    balance = 0;

    lcd.clear();
    lcd.print("Done");
    delay(2000);

    lcd.clear();
  }
}

// GREEDY ALGORITHM 
void dispenseChange(int change) {

  int coins[] = {10, 5, 2, 1};

  for (int i = 0; i < 4; i++) {
    while (change >= coins[i]) {

      // Show coin clearly
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Dispensing");
      lcd.setCursor(0, 1);
      lcd.print("Coin ");
      lcd.print(coins[i]);

      //CLEAN PULSE 
      digitalWrite(ledPin, HIGH);
      delay(400);   // ON (visible)
      digitalWrite(ledPin, LOW);
      delay(600);   // OFF (clear gap)

      change -= coins[i];
    }
  }
}

//LED PULSE 
void pulseLED() {
  digitalWrite(ledPin, HIGH);
  delay(300);
  digitalWrite(ledPin, LOW);
  delay(300);
}
