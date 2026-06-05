#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// =====================
// PIN DEFINITIONS
// =====================
#define DHTPIN 4
#define DHTTYPE DHT11

#define MOTOR_PIN_ENA 14
#define MOTOR_PIN_IN1 27
#define MOTOR_PIN_IN2 26

// =====================
// TEMP SETTINGS
// =====================
#define TEMPERATURE_THRESHOLD 25
#define TEMPERATURE_THRESHOLD1 29

// =====================
// PWM SETTINGS
// =====================
#define PWM_FREQ 5000
#define PWM_RESOLUTION 8

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(115200);
  dht.begin();

  pinMode(MOTOR_PIN_IN1, OUTPUT);
  pinMode(MOTOR_PIN_IN2, OUTPUT);

  // New ESP32 PWM syntax
  ledcAttach(MOTOR_PIN_ENA, PWM_FREQ, PWM_RESOLUTION);

  // LCD I2C
  Wire.begin(21, 22);   // SDA, SCL
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Temperature:");
}

void loop() {
  delay(2000);

  float temperature = dht.readTemperature();

  if (isnan(temperature)) {
    Serial.println("Failed to read temperature!");
    return;
  }

  Serial.print("Temp: ");
  Serial.println(temperature);

  // Show temp
  lcd.setCursor(12, 0);
  lcd.print("    ");
  lcd.setCursor(12, 0);
  lcd.print(temperature, 1);
  lcd.print((char)223);
  lcd.print("C");

  // Clear line 2
  lcd.setCursor(0, 1);
  lcd.print("                ");

  if (temperature > TEMPERATURE_THRESHOLD1) {
    // MAX SPEED
    ledcWrite(MOTOR_PIN_ENA, 255);
    digitalWrite(MOTOR_PIN_IN1, HIGH);
    digitalWrite(MOTOR_PIN_IN2, LOW);

    lcd.setCursor(0, 1);
    lcd.print("Fan Speed: Max");
  }
  else if (temperature > TEMPERATURE_THRESHOLD) {
    // MEDIUM SPEED
    ledcWrite(MOTOR_PIN_ENA, 30);
    digitalWrite(MOTOR_PIN_IN1, HIGH);
    digitalWrite(MOTOR_PIN_IN2, LOW);

    lcd.setCursor(0, 1);
    lcd.print("Fan Speed: Med");
  }
  else {
    // OFF
    ledcWrite(MOTOR_PIN_ENA, 0);
    digitalWrite(MOTOR_PIN_IN1, LOW);
    digitalWrite(MOTOR_PIN_IN2, LOW);

    lcd.setCursor(0, 1);
    lcd.print("Fan is Off");
  }
}