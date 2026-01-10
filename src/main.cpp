// #include <Arduino.h>
#include <WiFi.h>
#include <ArduinoOTA.h>
#include "ring_animation.h"
#include "config.h"

const uint16_t switchPin = 1; // GPIO pin connected to the switch
const uint8_t leftKneePin = 3;
const uint8_t rightShoulderPin = 8;
const uint8_t headPin = 4;
const uint8_t chestPin = 7;

const uint8_t rightKneePin = 5;

const uint8_t lettShoulderPin = 6;

RingAnimation ringAnim(24, 0);

unsigned long lastRippleTime = 0;

void bootupSequence() {
    ringAnim.pulseDimWhite(); // Start continuous fade

    // Knees
    digitalWrite(leftKneePin, HIGH);
    digitalWrite(rightKneePin, HIGH);
    delay(100);
    digitalWrite(leftKneePin, LOW);
    digitalWrite(rightKneePin, LOW);
    delay(100);
    digitalWrite(leftKneePin, HIGH);
    digitalWrite(rightKneePin, HIGH);
    delay(500);

    // Chest
    digitalWrite(chestPin, HIGH);
    delay(100);
    digitalWrite(chestPin, LOW);
    delay(100);
    digitalWrite(chestPin, HIGH);
    delay(500);

    // Shoulders
    digitalWrite(lettShoulderPin, HIGH);
    digitalWrite(rightShoulderPin, HIGH);
    delay(100);
    digitalWrite(lettShoulderPin, LOW);
    digitalWrite(rightShoulderPin, LOW);
    delay(100);
    digitalWrite(lettShoulderPin, HIGH);
    digitalWrite(rightShoulderPin, HIGH);
    delay(500);

    // Head
    digitalWrite(headPin, HIGH);
    delay(100);
    digitalWrite(headPin, LOW);
    delay(100);
    digitalWrite(headPin, HIGH);
    delay(500);

    // All on, now flicker all 3 times
    for (int i = 0; i < 3; i++) {
        digitalWrite(leftKneePin, LOW);
        digitalWrite(rightKneePin, LOW);
        digitalWrite(chestPin, LOW);
        digitalWrite(lettShoulderPin, LOW);
        digitalWrite(rightShoulderPin, LOW);
        digitalWrite(headPin, LOW);
        delay(200);
        digitalWrite(leftKneePin, HIGH);
        digitalWrite(rightKneePin, HIGH);
        digitalWrite(chestPin, HIGH);
        digitalWrite(lettShoulderPin, HIGH);
        digitalWrite(rightShoulderPin, HIGH);
        digitalWrite(headPin, HIGH);
        delay(200);
    }
}

void ripple() {
    // Ripple up through levels: knees, chest, shoulders, head
    // For each level: disable, wait 0.1s, enable, wait 0.1s

    // Knees
    digitalWrite(leftKneePin, LOW);
    digitalWrite(rightKneePin, LOW);
    delay(40);
    digitalWrite(leftKneePin, HIGH);
    digitalWrite(rightKneePin, HIGH);
    delay(40);

    // Chest
    digitalWrite(chestPin, LOW);
    delay(40);
    digitalWrite(chestPin, HIGH);
    delay(40);

    // Shoulders
    digitalWrite(lettShoulderPin, LOW);
    digitalWrite(rightShoulderPin, LOW);
    delay(40);
    digitalWrite(lettShoulderPin, HIGH);
    digitalWrite(rightShoulderPin, HIGH);
    delay(40);

    // Head
    digitalWrite(headPin, LOW);
    delay(40);
    digitalWrite(headPin, HIGH);
    delay(40);
}

void setup(){
    delay(1000);
    Serial.begin(115200);
    WiFi.begin(ssid, password);
    Serial.println("Connecting to WiFi...");
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\nWiFi connected!");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());

    ArduinoOTA.begin();
    ArduinoOTA.setHostname("barbados.local");
    ArduinoOTA.onStart([]() {
        Serial.println("OTA Start");
    });
    ArduinoOTA.onEnd([]() {
        Serial.println("OTA End");
    });
    ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
        Serial.printf("OTA Progress: %u%%\r", (progress / (total / 100)));
    });
    ArduinoOTA.onError([](ota_error_t error) {
        Serial.printf("OTA Error[%u]: ", error);
        if (error == OTA_AUTH_ERROR) Serial.println("Auth Failed");
        else if (error == OTA_BEGIN_ERROR) Serial.println("Begin Failed");
        else if (error == OTA_CONNECT_ERROR) Serial.println("Connect Failed");
        else if (error == OTA_RECEIVE_ERROR) Serial.println("Receive Failed");
        else if (error == OTA_END_ERROR) Serial.println("End Failed");
    });
    Serial.println("OTA ready");
    pinMode(leftKneePin, OUTPUT);
    pinMode(rightKneePin, OUTPUT);
    pinMode(chestPin, OUTPUT);
    pinMode(lettShoulderPin, OUTPUT);
    pinMode(rightShoulderPin, OUTPUT);
    pinMode(headPin, OUTPUT);
    pinMode(switchPin, INPUT_PULLUP);
    gpio_wakeup_enable((gpio_num_t)switchPin, GPIO_INTR_LOW_LEVEL);
    gpio_deep_sleep_wakeup_enable((gpio_num_t)switchPin, GPIO_INTR_LOW_LEVEL);
    esp_sleep_enable_gpio_wakeup();
    Serial.println("Switch is OFF. Entering deep sleep.");
    ringAnim.begin();
    printf("Cylon Eye with NeoPixelBus\n");
    if (digitalRead(switchPin) == LOW) {
        bootupSequence();
    }

}

void loop(){
    ArduinoOTA.handle();
    if (digitalRead(switchPin) == HIGH) {
        ringAnim.clear();
        delay(100);
        esp_deep_sleep_start();

    } else {
        ringAnim.update();
        if (millis() - lastRippleTime >= 10000) {
            ripple();
            lastRippleTime = millis();
        }
    }
}
