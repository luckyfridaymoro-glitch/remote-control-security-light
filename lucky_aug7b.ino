void setup() {
  // put your setup code here, to run once:
#include <LiquidCrystal.h>
#include <DHT.h>

// LCD pin configuration: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 5, 4, 3, 6);

// DHT sensor setup
#define DHTPIN 2
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// Soil moisture sensor
#define SOIL_PIN A0

// Relay pin
#define RELAY_PIN 7

void setup() {
  lcd.begin(16, 2); // Initialize LCD
  dht.begin();      // Initialize DHT sensor
  pinMode(SOIL_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW); // Start with pump off

  lcd.print("Smart Farming");
  delay(2000);
  lcd.clear();
}

void loop() {
  int soilMoisture = analogRead(SOIL_PIN);
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  // Display readings
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temperature);
  lcd.print("C H:");
  lcd.print(humidity);
  lcd.print("%");

  lcd.setCursor(0, 1);
  lcd.print("Soil:");
  lcd.print(soilMoisture);

  // Soil moisture threshold (adjust as needed)
  if (soilMoisture < 400) {
    digitalWrite(RELAY_PIN, HIGH); // Turn on pump
    lcd.setCursor(10, 1);
    lcd.print("WATER");
  } else {
    digitalWrite(RELAY_PIN, LOW); // Turn off pump
    lcd.setCursor(10, 1);
    lcd.print("     "); // Clear "WATER"
  }

  delay(2000); // Wait before next reading
}

}

void loop() {
  // put your main code here, to run repeatedly:

}
