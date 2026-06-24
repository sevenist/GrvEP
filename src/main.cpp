#include <Arduino.h>
#include "logger.h"

#include "mux.h"
#include "keyboard.h"
#include "HWConfig.h"
#include "Leds.h"
#include "U8g2lib.h"
#include "oled.h"
#include "joystick.h"
// include "synthGFXlib.h"
// include "audioSynth.h"
// include "audioSample.h"

#define HAS_KBD

CRGB leds[NUM_LEDS];
U8G2_SH1107_128X128_F_HW_I2C u8g2(U8G2_R2, U8X8_PIN_NONE, OLEDSCL, OLEDSDA);

void solid(CRGB c, const char *name)
{
  fill_solid(leds, NUM_LEDS, c);
  FastLED.show();
}

void setup()
{
  Serial.begin(115200);
  delay(500); // give USB/serial a moment

  setup_leds();
  test_leds(); // ok

#ifdef HAS_KBD
  setupKeyboard();
#endif
  setupJoystick();
  pinMode(PWR_ON_EN, OUTPUT);
  pinMode(MUX_COM, INPUT);
  // setupOled();
  joystickCalibration();
}

Multiplexer mux(MUX_S0, MUX_S1, MUX_S2, MUX_S3, MUX_COM);
void logMuxValues()
{
  // For puTTY com monitor users
  Serial.print("\033[2J"); // clear screen
  Serial.print("\033[H");  // cursor to top-left

  bool linejump = false;
  for (uint8_t addr = 2; addr < 16; addr++)
  {
    Serial.print("CH");
    Serial.print(addr);
    Serial.print(":\t");
    Serial.println(mux.getValue(addr) >> 2);
    if (linejump)
    {
      Serial.println();
      linejump = true;
    }
    else
    {
      linejump = false;
    }
  }
  Serial.println();
}

void draw(void)
{
  int x = getJoyX();
  int y = getJoyY();

  oled.clearBuffer();

  oled.drawDisc(x + 64, y + 64, 10);

  Serial.print(rawX);
  Serial.print(" ,");
  Serial.println(rawY);

  oled.sendBuffer();
}

void loop()
{
  solid(CRGB::White, "WHITE");
  FastLED.clear(false);
  logMuxValues();
  /* POWER OFF ENABLE ON DEV BUTTON
  if (mux.getValue(0))
  {
    digitalWrite(PWR_ON_EN, false);
  }
  else
  {
    digitalWrite(PWR_ON_EN, true);
  }*/
  Serial.print("PWR button: ");
  Serial.println(digitalRead(PWR_SENSE));

  Serial.print("button pressed :");
  Serial.println(mux.getValue(0));

  Serial.print("battery raw value :"); // TODO convert to V
  Serial.println(mux.getValue(1));
#ifdef HAS_KBD
  poll_keyboard();
#endif
  delay(50);
  //testOled();
}
