#include "oled.h"

U8G2_SH1107_128X128_F_HW_I2C oled(U8G2_R2, OLEDSCL,OLEDSDA, U8X8_PIN_NONE);

void setupOled()
{
    Wire.begin(OLEDSCL, OLEDSDA);
    oled.begin();
    oled.sendF("ca", 0xD3, -32); // Display offset sh1107
    oled.clearBuffer();
    // oled.setDrawColor(1);
    oled.drawDisc(64, 64, 20);
    oled.drawBox(40, 40, 20, 20);
    oled.sendBuffer();
}

void testOled()
{
    oled.clearBuffer();
    // oled.setDrawColor(1);
    oled.drawDisc(64, 64, 20);
    oled.drawBox(40, 40, 20, 20);
    oled.sendBuffer();
};
