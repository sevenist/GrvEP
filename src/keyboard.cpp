#include "logger.h"
#include "keyboard.h"
#include "HWConfig.h"

Adafruit_TCA8418 keyboard;

#define REG_KP_GPIO1 0x1D
#define REG_KP_GPIO2 0x1E
#define REG_KP_GPIO3 0x1F


void setupKeyboard()
{
  LOG("2ND HW I2C INIT SUCCESSFULL");
  LOG(
    Wire1.begin(KBDSDA, KBDSCL, 50000)
  );

  delay(500);

  if (!keyboard.begin(TCA8418_DEFAULT_ADDR, &Wire1))
  {
    Serial.println("begin() FAILED");
    while (1)
    delay(100);
  }else{
    Serial.println("KEYBOARD INIT SUCCESSFULL");
  }
  if (keyboard.matrix(5, 8))
    LOG("keyboard MATRIX CONFIG SUCCESSFULL");
}

void poll_keyboard()
{
  while (keyboard.available() > 0)
  {
    int k = keyboard.getEvent();
    bool press = k & 0x80;
    k = (k & 0x7F) - 1;
    Serial.printf("%s R:%d C:%d\n\r", press ? "PRESS" : "RELEASE", k / 10, k % 10);
  }
}