#ifndef INC_LED_DISPLAY_H_
#define INC_LED_DISPLAY_H_

#include "global.h"

void clearAllTrafficLeds(void);
void setTrafficLightRoad1(GPIO_PinState red, GPIO_PinState amber, GPIO_PinState green);
void setTrafficLightRoad2(GPIO_PinState red, GPIO_PinState amber, GPIO_PinState green);

void toggleAllRedLeds(void);
void toggleAllAmberLeds(void);
void toggleAllGreenLeds(void);

void display7SEG(int num);
void update7SEG(int index);
void updateClockBuffer(int val1, int val2);

#endif /* INC_LED_DISPLAY_H_ */
