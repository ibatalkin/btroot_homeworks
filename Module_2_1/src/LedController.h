#pragma once

class LedController {
public:
    enum class LedState {
        OFF,
        ON
    };

public:
    LedController();
    void init(const int pin);
    void setState(const LedState state);
    LedState getState() const { return m_currentState; };

private:
    int m_ledPin;
    LedState m_currentState;
};