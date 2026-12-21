#pragma once
#include <cstdint>

class LedController {
public:
    enum class LedState {
        OFF,
        ON
    };

public:
    LedController();
    void init(const uint8_t pin);
    void setState(const LedState state);
    LedState getState() const { return m_currentState; };

private:
    uint8_t m_ledPin;
    LedState m_currentState;
};