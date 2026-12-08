#include <LiquidCrystal_I2C.h>
#include <DHT.h>

#define DHTPIN 2
#define DHTTYPE DHT11

const int FAN_PIN = 8;
const int RED_LED_PIN = 9;

const float FAN_OFF_BELOW_C = 28.2;
const float OVERHEAT_AT_OR_ABOVE_C = 38.7;

LiquidCrystal_I2C lcd(0x27, 16, 2);
DHT dht(DHTPIN, DHTTYPE);

bool alertLedState = LOW;

void setup() {
  Serial.begin(9600);
  dht.begin();

  lcd.init();
  lcd.backlight();
  lcd.clear();

  pinMode(FAN_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);

  digitalWrite(FAN_PIN, LOW);
  digitalWrite(RED_LED_PIN, LOW);

  lcd.setCursor(0, 0);
  lcd.print("Temp Controller");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(1500);
  lcd.clear();
}

void printPaddedLine(int row, const String& text) {
  lcd.setCursor(0, row);
  for (int i = 0; i < 16; i++) {
    if (i < (int)text.length()) {
      lcd.print(text[i]);
    } else {
      lcd.print(' ');
    }
  }
}

void handleSerialCommand() {
  if (!Serial.available()) {
    return;
  }

  String cmd = Serial.readStringUntil('\n');
  cmd.trim();
  cmd.toUpperCase();

  if (cmd == "ON") {
    digitalWrite(FAN_PIN, HIGH);
    Serial.println("Command received: FAN ON");
  } else if (cmd == "OFF") {
    digitalWrite(FAN_PIN, LOW);
    alertLedState = LOW;
    digitalWrite(RED_LED_PIN, LOW);
    Serial.println("Command received: FAN OFF");
  }
}

void loop() {
  handleSerialCommand();

  float tempC = dht.readTemperature();

  if (isnan(tempC)) {
    Serial.println("DHT11 read error (NaN)");
    printPaddedLine(0, "Temp: Read Err");
    printPaddedLine(1, "Check DHT11 D2");
    delay(1000);
    return;
  }

  Serial.print("Temperature: ");
  Serial.print(tempC, 1);
  Serial.println(" C");

  String line0 = "Temp: " + String(tempC, 1) + " C";
  printPaddedLine(0, line0);

  if (tempC < FAN_OFF_BELOW_C) {
    digitalWrite(FAN_PIN, LOW);
    alertLedState = LOW;
    digitalWrite(RED_LED_PIN, LOW);
    printPaddedLine(1, "Mode: Normal");
  } else if (tempC >= OVERHEAT_AT_OR_ABOVE_C) {
    digitalWrite(FAN_PIN, HIGH);
    alertLedState = !alertLedState;
    digitalWrite(RED_LED_PIN, alertLedState);
    printPaddedLine(1, "ALERT: Overheat!");
  } else {
    // Hysteresis band (28.2 C to 38.6 C): keep current fan state
    bool fanIsOn = (digitalRead(FAN_PIN) == HIGH);
    if (!fanIsOn) {
      alertLedState = LOW;
      digitalWrite(RED_LED_PIN, LOW);
    }
    printPaddedLine(1, fanIsOn ? "Hold: Fan ON" : "Hold: Fan OFF");
  }

  delay(500);
}