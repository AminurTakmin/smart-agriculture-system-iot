#include "DHT.h"
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

LiquidCrystal_I2C lcd1(0x23, 16, 2);
LiquidCrystal_I2C lcd2(0x27, 16, 2);

Servo myServo;

#define DHTPIN1 6
#define DHTPIN2 7
#define DHTTYPE DHT11
DHT dht1(DHTPIN1, DHTTYPE);
DHT dht2(DHTPIN2, DHTTYPE);

#define SOIL_MOISTURE_PIN1 A0
#define SOIL_MOISTURE_PIN2 A1
#define LDR_PIN A10
#define LDR_THRESHOLD 200
#define LED_PIN 2
#define BUZZER_PIN 5
#define IR_PIN 8
#define RED_LED_PIN1 3
#define RED_LED_PIN2 4

#define SOIL_THRESHOLD1 20
#define SOIL_THRESHOLD2 10
#define TEMP_THRESHOLD 20

int readSoilMoisture(int pin) {
    int soilMoistureRaw = analogRead(pin);
    return map(soilMoistureRaw, 1023, 0, 0, 100);
}

void updateLCD(LiquidCrystal_I2C &lcd, float temperature, float humidity, int soilMoisture) {
    lcd.setCursor(4, 0); 
    lcd.print(temperature, 1);
    
    lcd.setCursor(12, 0); 
    lcd.print(humidity, 1);
    
    lcd.setCursor(4, 1); 
    lcd.print(soilMoisture);

    if (soilMoisture < 10) {
        lcd.print(" ");
    }
    
    lcd.print("%");
}

void controlLEDs(int soilMoisture1, int soilMoisture2, float temperature1, float temperature2) {
    bool RedLed1On = soilMoisture1 < SOIL_THRESHOLD1 && temperature1 > TEMP_THRESHOLD;
    bool RedLed2On = soilMoisture2 < SOIL_THRESHOLD2 && temperature2 > TEMP_THRESHOLD;

    digitalWrite(RED_LED_PIN1, RedLed1On ? HIGH : LOW);
    digitalWrite(RED_LED_PIN2, RedLed2On ? HIGH : LOW);
}

void controlBuzzer() {
    int irState = digitalRead(IR_PIN);
    bool RedLed1State = digitalRead(RED_LED_PIN1);
    bool RedLed2State = digitalRead(RED_LED_PIN2);

    if (irState == LOW) {
        noTone(BUZZER_PIN);
    } else {
        if (RedLed1State || RedLed2State) {
            tone(BUZZER_PIN, 1000);
        } else {
            noTone(BUZZER_PIN);
        }
    }
}

void controlLDR() {
    int ldrValue = analogRead(LDR_PIN);
    digitalWrite(LED_PIN, ldrValue < LDR_THRESHOLD ? HIGH : LOW);
}

void controlServo() {
    if (digitalRead(IR_PIN) == LOW) {
        for (int pos = 90; pos <= 180; pos++) {
            myServo.write(pos);
            delay(40);
        }
        delay(5000);
        for (int pos = 180; pos >= 90; pos--) {
            myServo.write(pos);
            delay(40);
        }
    }
}

void setup() {
    Serial.begin(9600);
    dht1.begin();
    dht2.begin();

    pinMode(LED_PIN, OUTPUT);
    pinMode(BUZZER_PIN, OUTPUT);
    pinMode(IR_PIN, INPUT);
    pinMode(RED_LED_PIN1, OUTPUT);
    pinMode(RED_LED_PIN2, OUTPUT);
    myServo.attach(9, 500, 2500);

    lcd1.init();
    lcd1.backlight();
    lcd1.setCursor(0, 0); lcd1.print("T1:");
    lcd1.setCursor(8, 0); lcd1.print(" H1:");
    lcd1.setCursor(0, 1); lcd1.print("M1:");

    lcd2.init();
    lcd2.backlight();
    lcd2.setCursor(0, 0); lcd2.print("T2:");
    lcd2.setCursor(8, 0); lcd2.print(" H2:");
    lcd2.setCursor(0, 1); lcd2.print("M2:");
}

void loop() {
    float temperature1 = dht1.readTemperature();
    float humidity1 = dht1.readHumidity();
    float temperature2 = dht2.readTemperature();
    float humidity2 = dht2.readHumidity();

    int soilMoisture1 = readSoilMoisture(SOIL_MOISTURE_PIN1);
    int soilMoisture2 = readSoilMoisture(SOIL_MOISTURE_PIN2);

    updateLCD(lcd1, temperature1, humidity1, soilMoisture1);
    updateLCD(lcd2, temperature2, humidity2, soilMoisture2);

    controlLEDs(soilMoisture1, soilMoisture2, temperature1, temperature2);
    controlBuzzer();
    controlLDR();
    controlServo();

    delay(2000);
}
