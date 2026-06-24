#pragma once
#include <Arduino.h>
#include "Adafruit_TCA8418.h"

extern Adafruit_TCA8418 keyboard;
void setupKeyboard();
void poll_keyboard();
