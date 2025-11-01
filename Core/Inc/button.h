#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

#include "main.h"
#include "software_timer.h"

#define NORMAL_STATE 			SET
#define PRESSED_STATE 			RESET
#define NUM_OF_BUTTONS 			3
int long_flag[NUM_OF_BUTTONS];
int isButtonPressed(int index);
int isButtonPressed1s(int index);
void getKeyInput();

#endif /* INC_BUTTON_H_ */
