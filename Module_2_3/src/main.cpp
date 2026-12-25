#include <Arduino.h>

class BlinkingLed
{
  public:
    constexpr BlinkingLed(u8_t pin, u16_t timeInterval) 
      : m_pin(pin), m_timeInterval(timeInterval) {}

    void Init()
    {
      pinMode(m_pin, OUTPUT);
      digitalWrite(m_pin, LOW);

      m_changeStateTime = millis();
    }

    void UpdateLed()
    {
      const unsigned long currentTime = millis();
      if(currentTime - m_changeStateTime >= m_timeInterval)
      {
        m_changeStateTime = currentTime;
        m_turnedOn = !m_turnedOn;
        digitalWrite(m_pin, m_turnedOn ? HIGH : LOW);
      }
    }

  private:
    const u8_t m_pin;
    const u16_t m_timeInterval;

    unsigned long m_changeStateTime = 0;
    bool m_turnedOn = false;
};

constexpr u8_t LED_RED_PIN = 4;
constexpr u8_t LED_GREEN_PIN = 5;
constexpr u8_t LED_BLUE_PIN = 6;

BlinkingLed redLed(LED_RED_PIN, 200);
BlinkingLed greenLed(LED_GREEN_PIN, 500);
BlinkingLed blueLed(LED_BLUE_PIN, 1000);

void setup() {
  redLed.Init();
  greenLed.Init();
  blueLed.Init();
}

void loop() {
  redLed.UpdateLed();
  greenLed.UpdateLed();
  blueLed.UpdateLed();
}