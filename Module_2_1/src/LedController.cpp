#include "LedController.h"
#include <Arduino.h>

LedController::LedController() : 
    m_ledPin(0),
    m_currentState(LedState::OFF)
{
}

void LedController::init(const uint8_t pin) {
    m_ledPin = pin;
    pinMode(m_ledPin, OUTPUT);
    setState(LedState::OFF);
}

void LedController::setState(const LedState state) {
    m_currentState = state;
    digitalWrite(m_ledPin, (state == LedState::ON) ? HIGH : LOW);
}