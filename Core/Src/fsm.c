#include "fsm.h"

int status = INIT;
int State = 0;
void fsm_traffic_light(){
	switch(status){

	//INIT
	case INIT:
		status = MODE1;
		break;

	//MODE1
	case MODE1:
		status = RED_GREEN;
		//Set up LED
		HAL_GPIO_WritePin(RED_1_GPIO_Port, RED_1_Pin, RESET);
		HAL_GPIO_WritePin(YELLOW_1_GPIO_Port, YELLOW_1_Pin, SET);
		HAL_GPIO_WritePin(GREEN_1_GPIO_Port, GREEN_1_Pin, SET);
		HAL_GPIO_WritePin(RED_1_GPIO_Port, RED_2_Pin, SET);
		HAL_GPIO_WritePin(YELLOW_2_GPIO_Port, YELLOW_2_Pin, SET);
		HAL_GPIO_WritePin(GREEN_2_GPIO_Port, GREEN_2_Pin, RESET);

		//Set up default value
		counter1 = counter2 = 1;
		index_led = 0;
		updateLedBufferMode1();
		update7SEG(index_led);

		//Set timer
		setTimer(0, GREEN * 1000);	// Set timer for RED_GREEN
		setTimer(1, 1000);			// Set timer for updateLedBufferMode1
		setTimer(2, SEG7_SCAN_TIME);			// Set timer for 7SEG LED
		clearTimer(3);				// Clear timer for blinking LED

		break;

	case RED_GREEN:
		//Set up LED
		HAL_GPIO_WritePin(RED_1_GPIO_Port, RED_1_Pin, RESET);
		HAL_GPIO_WritePin(YELLOW_1_GPIO_Port, YELLOW_1_Pin, SET);
		HAL_GPIO_WritePin(RED_2_GPIO_Port, RED_2_Pin, SET);
		HAL_GPIO_WritePin(GREEN_2_GPIO_Port, GREEN_2_Pin, RESET);

		if (timer_flag[0] == 1){
			status = RED_YELLOW;
			setTimer(0, YELLOW * 1000);
		}

		if (timer_flag[1] == 1){
			updateLedBufferMode1();
			setTimer(1, 1000);
		}

		if (timer_flag[2] == 1){
			update7SEG(index_led);
			setTimer(2, SEG7_SCAN_TIME);
		}
		// If button 1 is pressed, come to MODE2
		if (isButtonPressed(0) == 1){
			status = Manual_MODE;
		}
		break;

	case RED_YELLOW:
		//Set up LED
		HAL_GPIO_WritePin(GREEN_2_GPIO_Port, GREEN_2_Pin, SET);
		HAL_GPIO_WritePin(YELLOW_2_GPIO_Port, YELLOW_2_Pin, RESET);

		if (timer_flag[0] == 1){
			status = GREEN_RED;
			setTimer(0, GREEN * 1000);
		}

		if (timer_flag[1] == 1){
			updateLedBufferMode1();
			setTimer(1, 1000);
		}

		if (timer_flag[2] == 1){
			update7SEG(index_led);
			setTimer(2, SEG7_SCAN_TIME);
		}
		// If button 1 is pressed, come to MODE2
		if (isButtonPressed(0) == 1){
			status = Manual_MODE;
		}
		break;

	case GREEN_RED:
		//Set up LED
		HAL_GPIO_WritePin(RED_1_GPIO_Port, RED_1_Pin, SET);
		HAL_GPIO_WritePin(GREEN_1_GPIO_Port, GREEN_1_Pin, RESET);
		HAL_GPIO_WritePin(YELLOW_2_GPIO_Port, YELLOW_2_Pin, SET);
		HAL_GPIO_WritePin(RED_2_GPIO_Port, RED_2_Pin, RESET);

		if (timer_flag[0] == 1){
			status = YELLOW_RED;
			setTimer(0, YELLOW * 1000);
		}

		if (timer_flag[1] == 1){
			updateLedBufferMode1();
			setTimer(1, 1000);
		}

		if (timer_flag[2] == 1){
			update7SEG(index_led);
			setTimer(2, SEG7_SCAN_TIME);
		}
		// If button 1 is pressed, come to MODE2
		if (isButtonPressed(0) == 1){
			status = Manual_MODE;
		}
		break;

	case YELLOW_RED:
		//Set up LED
		HAL_GPIO_WritePin(YELLOW_1_GPIO_Port, YELLOW_1_Pin, RESET);
		HAL_GPIO_WritePin(GREEN_1_GPIO_Port, GREEN_1_Pin, SET);

		if (timer_flag[0] == 1){
			status = RED_GREEN;
			setTimer(0, GREEN * 1000);
		}

		if (timer_flag[1] == 1){
			updateLedBufferMode1();
			setTimer(1, 1000);
		}

		if (timer_flag[2] == 1){
			update7SEG(index_led);
			setTimer(2, SEG7_SCAN_TIME);
		}
		// If button 1 is pressed, come to MODE2
		if (isButtonPressed(0) == 1){
			status = Manual_MODE;
		}
		break;
	case Manual_MODE:
		HAL_GPIO_WritePin(SEG_A_GPIO_Port, SEG_A_Pin, SET);
		HAL_GPIO_WritePin(SEG_A_GPIO_Port, SEG_B_Pin, SET);
		HAL_GPIO_WritePin(SEG_A_GPIO_Port, SEG_C_Pin, SET);
		HAL_GPIO_WritePin(SEG_A_GPIO_Port, SEG_D_Pin, SET);
		HAL_GPIO_WritePin(SEG_A_GPIO_Port, SEG_E_Pin, SET);
		HAL_GPIO_WritePin(SEG_A_GPIO_Port, SEG_F_Pin, SET);
		HAL_GPIO_WritePin(SEG_A_GPIO_Port, SEG_G_Pin, SET);
		if(isButtonPressed(1)==1){
			State = State^1;
			HAL_GPIO_WritePin(RED_1_GPIO_Port, RED_1_Pin, State);
			HAL_GPIO_WritePin(RED_1_GPIO_Port, GREEN_1_Pin, !State);
			HAL_GPIO_WritePin(RED_2_GPIO_Port, RED_2_Pin, !State);
			HAL_GPIO_WritePin(RED_1_GPIO_Port, GREEN_2_Pin, State);
			HAL_GPIO_WritePin(RED_1_GPIO_Port, YELLOW_2_Pin, SET);
			HAL_GPIO_WritePin(RED_1_GPIO_Port, YELLOW_1_Pin, SET);
		}
		if (isButtonPressed(0) == 1){
			status = MODE2;
		}
		if (isButtonPressed(2) == 1){
			status = MODE1;
		}




		break;

	//MODE2
	case MODE2:
		status = AUTO_RED;
		//Set up RED LED
		HAL_GPIO_WritePin(RED_1_GPIO_Port, RED_1_Pin, RESET);
		HAL_GPIO_WritePin(YELLOW_1_GPIO_Port, YELLOW_1_Pin, SET);
		HAL_GPIO_WritePin(GREEN_1_GPIO_Port, GREEN_1_Pin, SET);
		HAL_GPIO_WritePin(RED_1_GPIO_Port, RED_1_Pin, RESET);
		HAL_GPIO_WritePin(YELLOW_2_GPIO_Port, YELLOW_2_Pin, SET);
		HAL_GPIO_WritePin(GREEN_2_GPIO_Port, GREEN_2_Pin, SET);

		index_led = 0;
		updateLedBufferMode2();
		update7SEG(index_led);

		setTimer(2, SEG7_SCAN_TIME);			// Set timer for 7SEG LED
		setTimer(3, 500);			// Set timer for blinking LED
		clearTimer(0);				// Clear timer display LED in MODE1
		clearTimer(1);				// Clear timer update buffer
		t = RED;
		break;

	case AUTO_RED:
		if (timer_flag[2] == 1){
			updateLedBufferMode2();
			update7SEG(index_led);
			setTimer(2, 200);
		}
		if (timer_flag[3] == 1){
			HAL_GPIO_TogglePin(RED_1_GPIO_Port, RED_1_Pin);
			HAL_GPIO_TogglePin(RED_2_GPIO_Port, RED_2_Pin);
			setTimer(3, 200);
		}
		if (isButtonPressed(0) == 1){
			status = MODE3;
		}

		if (isButtonPressed(1) == 1){
			if (t > 99) {
				t = 0;
				RED = 0;
			} else {
					t++;
					RED++;
				}
		}

		if (isButtonPressed(2) == 1){
			status = MODE3;
			RED = t;
		}
		break;

	//MODE3
	case MODE3:
		status = AUTO_YELLOW;
		//Set up YELLOW LED
		HAL_GPIO_WritePin(RED_1_GPIO_Port, RED_1_Pin, SET);
		HAL_GPIO_WritePin(YELLOW_1_GPIO_Port, YELLOW_1_Pin, RESET);
		HAL_GPIO_WritePin(GREEN_1_GPIO_Port, GREEN_1_Pin, SET);
		HAL_GPIO_WritePin(RED_2_GPIO_Port, RED_2_Pin, SET);
		HAL_GPIO_WritePin(YELLOW_2_GPIO_Port, YELLOW_2_Pin, RESET);
		HAL_GPIO_WritePin(GREEN_2_GPIO_Port, GREEN_2_Pin, SET);

		index_led = 0;
		updateLedBufferMode3();
		update7SEG(index_led);

		setTimer(2, SEG7_SCAN_TIME);			// Set timer for 7SEG LED
		setTimer(3, 500);			// Set timer for blinking LED
		clearTimer(0);				// Clear timer display LED in MODE1
		clearTimer(1);				// Clear timer update buffer
		t = YELLOW;
		break;

	case AUTO_YELLOW:
		if (timer_flag[2] == 1){
			updateLedBufferMode3();
			update7SEG(index_led);
			setTimer(2, SEG7_SCAN_TIME);
		}
		if (timer_flag[3] == 1){
			HAL_GPIO_TogglePin(YELLOW_1_GPIO_Port, YELLOW_1_Pin);
			HAL_GPIO_TogglePin(YELLOW_2_GPIO_Port, YELLOW_2_Pin);
			setTimer(3, 200);
		}
		if (isButtonPressed(0) == 1){
			status = MODE4;
		}
		if (isButtonPressed(1) == 1){
			if (t > 99) {
				t = 0;
				YELLOW = 0;
			} else {
				t++;
				YELLOW++;
			}
		}

		if (isButtonPressed(2) == 1){
			status = MODE4;
			YELLOW = t;
		}

		break;
	//MODE4
	case MODE4:
		status = AUTO_GREEN;
		//Set up GREEN LED
		HAL_GPIO_WritePin(RED_1_GPIO_Port, RED_1_Pin, SET);
		HAL_GPIO_WritePin(YELLOW_1_GPIO_Port, YELLOW_1_Pin, SET);
		HAL_GPIO_WritePin(GREEN_1_GPIO_Port, GREEN_1_Pin, RESET);
		HAL_GPIO_WritePin(RED_2_GPIO_Port, RED_2_Pin, SET);
		HAL_GPIO_WritePin(YELLOW_2_GPIO_Port, YELLOW_2_Pin, SET);
		HAL_GPIO_WritePin(GREEN_2_GPIO_Port, GREEN_2_Pin, RESET);

		index_led = 0;
		updateLedBufferMode4();
		update7SEG(index_led);

		setTimer(2, SEG7_SCAN_TIME);			// Set timer for 7SEG LED
		setTimer(3, 500);			// Set timer for blinking LED
		clearTimer(0);				// Clear timer display LED in MODE1
		clearTimer(1);				// Clear timer update buffer
		t = GREEN;
		break;

	case AUTO_GREEN:
		if (timer_flag[2] == 1){
			updateLedBufferMode4();
			update7SEG(index_led);
			setTimer(2, SEG7_SCAN_TIME);
		}
		if (timer_flag[3] == 1){
			HAL_GPIO_TogglePin(GREEN_1_GPIO_Port, GREEN_1_Pin);
			HAL_GPIO_TogglePin(GREEN_2_GPIO_Port, GREEN_2_Pin);
			setTimer(3, 200);
		}
		if (isButtonPressed(0) == 1){
			status = MODE1;
		}
		if (isButtonPressed(1) == 1){
			if (t > 99) {
				t = 0;
				GREEN = 0;
			} else {
				t++;
				GREEN++;
			}
		}

		if (isButtonPressed(2) == 1){
			GREEN = t;
			update();
			status = MODE1;
		}
		break;
	default:
		break;

	}
}
