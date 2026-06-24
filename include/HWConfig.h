#define NUM_LEDS 36 // set to how many LEDs are on your strip

//#define DATA_PIN GPIO_NUM_14
#define BRIGHTNESS 40
 // 0-255; keep low for a first test

//multiplexer Pin Config : 
#define MUX_S0      GPIO_NUM_18 //18
#define MUX_S1      GPIO_NUM_33 //33
#define MUX_S2      GPIO_NUM_35 //35    
#define MUX_S3      GPIO_NUM_34 //34
#define MUX_COM     GPIO_NUM_4  //4

//soft power-off system Pin Config
#define PWR_ON_EN   GPIO_NUM_6  //6
#define PWR_SENSE   GPIO_NUM_12 //12

//Keyboard Pin Config
#define KBDSDA      GPIO_NUM_42 //default : 41
#define KBDSCL      GPIO_NUM_41 //default : 42
#define LED_DATA_PIN GPIO_NUM_14 // extension KBD WS2812b LED input

#define OLEDSDA     GPIO_NUM_38 //38
#define OLEDSCL     GPIO_NUM_39 //39

#define JOYY GPIO_NUM_1
#define JOYX GPIO_NUM_2

#define I2S_SCK GPIO_NUM_10
#define I2S_DOUT GPIO_NUM_8
#define I2S_LRCK GPIO_NUM_7

