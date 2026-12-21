#include <Arduino.h>
#include "LedController.h"

constexpr unsigned short LED_PIN = 4;
constexpr unsigned short BUTTON_PIN = 5;
constexpr unsigned long BLINK_INTERVAL_MS = 1000;
constexpr unsigned long PRINT_AVERAGE_LOOP_TIME_INTERVAL = 1000;

LedController ledController;
unsigned long lastUpdateLedTime = 0;

unsigned long loopCounter = 0;
unsigned long loopsTime = 0;

unsigned long currentTime = 0;
unsigned long previousTime = 0;

enum class LedRegime {
    BLINK,
    ON,
    OFF
};

LedRegime currentLedRegime = LedRegime::BLINK;
volatile bool buttonPressed = false;
unsigned long lastButtonPressTime = 0;
constexpr unsigned long DEBOUNCE_DELAY_MS = 50;

void setup() {
    Serial.begin(115200);

    ledController.init(LED_PIN);
    lastUpdateLedTime = millis();

    pinMode(BUTTON_PIN, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), []() {
        buttonPressed = true;
    }, FALLING);

    previousTime = currentTime = millis();
}

void loop() {
    previousTime = currentTime;
    currentTime = millis();

    if(buttonPressed && (currentTime - lastButtonPressTime >= DEBOUNCE_DELAY_MS)) {
        lastButtonPressTime = currentTime;
        switch(currentLedRegime) {
            case LedRegime::BLINK:
                currentLedRegime = LedRegime::ON;
                ledController.setState(LedController::LedState::ON);
                break;
            case LedRegime::ON:
                currentLedRegime = LedRegime::OFF;
                ledController.setState(LedController::LedState::OFF);
                break;
            case LedRegime::OFF:
                currentLedRegime = LedRegime::BLINK;
                ledController.setState(LedController::LedState::ON);
                lastUpdateLedTime = currentTime;
                break;
        }
    }
    buttonPressed = false;

    if (currentLedRegime == LedRegime::BLINK &&
        currentTime - lastUpdateLedTime >= BLINK_INTERVAL_MS) {
        lastUpdateLedTime = currentTime;

        LedController::LedState newState = (ledController.getState() == LedController::LedState::ON) ? 
                                             LedController::LedState::OFF : 
                                             LedController::LedState::ON;
        ledController.setState(newState);
    }

    loopsTime += currentTime - previousTime;
    ++loopCounter;
    if(loopCounter % PRINT_AVERAGE_LOOP_TIME_INTERVAL == 0) {
        float averageLoopTime = (float)loopsTime / PRINT_AVERAGE_LOOP_TIME_INTERVAL;
        Serial.print("Average loop time: ");
        Serial.print(averageLoopTime, 3);
        Serial.println(" ms");
        loopsTime = 0;
    }
}
