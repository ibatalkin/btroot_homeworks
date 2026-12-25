#include <Arduino.h>

constexpr uint8_t RELAY_CONTROL_PIN = 4;
constexpr uint8_t RELAY_STATE_READ_PIN = 5;
constexpr uint8_t POTENTIOMETER_PIN = 6;
constexpr uint8_t MOTOR_PWM = 7;

// Relay state change
constexpr unsigned long relayChangeStateTime = 1000 * 1000;
unsigned long relayStartChangeStateTimer = 0;
bool relayOn = false;

// Relay state enabled
constexpr uint8_t TESTS_COUNT = 10;
uint16_t relayOnTimes[TESTS_COUNT];
uint8_t relayTestCount = 0;
volatile bool relayStateEnabled = false;
unsigned long relayDebounceTimer = 0;
constexpr unsigned long relayDebouceTime = 100 * 1000;

void setup()
{
  Serial.begin(115200);

  pinMode(RELAY_CONTROL_PIN, OUTPUT);
  pinMode(RELAY_STATE_READ_PIN, INPUT_PULLUP);
  attachInterrupt(RELAY_STATE_READ_PIN, []() { relayStateEnabled = true; }, FALLING);

  pinMode(POTENTIOMETER_PIN, INPUT);
  pinMode(MOTOR_PWM, OUTPUT);

  relayStartChangeStateTimer = micros();
}

void UpdateRelayLogic();
void UpdateMotorLogic();

void loop()
{
  UpdateRelayLogic();
  UpdateMotorLogic();
}

void UpdateRelayLogic()
{
  const unsigned long currentTime = micros();

  const bool changeRelayState = currentTime - relayStartChangeStateTimer >= relayChangeStateTime;
  if(changeRelayState)
  {
    relayOn = !relayOn;
    digitalWrite(RELAY_CONTROL_PIN, relayOn ? HIGH : LOW);
    relayStartChangeStateTimer = micros();
  }

  if(relayOn && relayStateEnabled &&
      currentTime - relayDebounceTimer >= relayDebouceTime)
  {
    relayDebounceTimer = currentTime;

    const uint16_t changeRelayStateTime = currentTime - relayStartChangeStateTimer;

    Serial.print("Relay activation delay: ");
    Serial.println(changeRelayStateTime);

    relayOnTimes[relayTestCount] = changeRelayStateTime;
    ++relayTestCount;
    if(relayTestCount >= TESTS_COUNT)
    {
      relayTestCount = 0;
      uint16_t testsSum = 0;
      for(int i = 0; i < TESTS_COUNT; ++i)
      {
        testsSum += relayOnTimes[i];
      }
      Serial.print("Average relay activation delay: ");
      Serial.println(testsSum / TESTS_COUNT);
    }
  }
  relayStateEnabled = false;
}

void UpdateMotorLogic()
{
  const uint16_t potentiometerValue = analogRead(POTENTIOMETER_PIN);
  const uint8_t pwm = map(potentiometerValue, 0, 4096, 0, 255);
  analogWrite(MOTOR_PWM, pwm);

  // Serial.print("Potentiometer: ");
  // Serial.print(potentiometerValue);
  // Serial.print("\t PWM: ");
  // Serial.println(pwm);
}