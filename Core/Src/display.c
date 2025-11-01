#include "display.h"
const uint8_t num_stack_10[10] = {
	    0b01000000, // 0: Tắt g. Bật a,b,c,d,e,f.
	    0b01111001, // 1: Tắt a,d,e,f,g. Bật b,c.
	    0b00100100, // 2: Tắt c,f. Bật a,b,g,e,d.
	    0b00110000, // 3: Tắt e,f. Bật a,b,g,c,d.
	    0b00011001, // 4: Tắt a,d,e. Bật f,g,b,c.
	    0b00010010, // 5: Tắt b,e. Bật a,f,g,c,d.
	    0b00000010, // 6: Tắt b. Bật a,f,e,d,c,g.
	    0b01111000, // 7: Tắt d,e,f,g. Bật a,b,c.
	    0b00000000, // 8: Bật tất cả.
	    0b00010000  // 9: Tắt e. Bật a,b,c,d,f,g.
};
void display7SEG(int num){

uint8_t num_select = num_stack_10[num];
		HAL_GPIO_WritePin(SEG_A_GPIO_Port, SEG_A_Pin, num_select & 1);
		HAL_GPIO_WritePin(SEG_A_GPIO_Port, SEG_B_Pin, num_select & 2);
		HAL_GPIO_WritePin(SEG_A_GPIO_Port, SEG_C_Pin, num_select & 4);
		HAL_GPIO_WritePin(SEG_A_GPIO_Port, SEG_D_Pin, num_select & 8);
		HAL_GPIO_WritePin(SEG_A_GPIO_Port, SEG_E_Pin, num_select & 16);
		HAL_GPIO_WritePin(SEG_A_GPIO_Port, SEG_F_Pin, num_select & 32);
		HAL_GPIO_WritePin(SEG_A_GPIO_Port, SEG_G_Pin, num_select & 64);

}

const int MAX_LED = 4;
int index_led = 0;
int led_buffer[4] = {1, 2, 3, 4};
void update7SEG(int index){
	switch(index){
		case 0:
			// Display the first 7 SEG with led_buffer [0]
			index_led = 1;
			HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, SET);
			HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, SET);
			HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, SET);
			display7SEG(led_buffer[0]);
			HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, RESET);
			break;
		case 1:
			// Display the second 7 SEG with led_buffer [1]
			index_led = 2;
			HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, SET);
			HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, SET);
			HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, SET);
			display7SEG(led_buffer[1]);
			HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, RESET);
			break;
		case 2:
			// Display the third 7 SEG with led_buffer [2]
			index_led = 3;
			HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, SET);
			HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, SET);
			HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, SET);
			display7SEG(led_buffer[2]);
			HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, RESET);
			break;
		case 3:
			// Display the forth 7 SEG with led_buffer [3]
			index_led = 0;
			HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, SET);
			HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, SET);
			HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, SET);
			display7SEG(led_buffer[3]);
			HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, RESET);
			break;
		default:
			break;
	}
}

int counter1 = 1, counter2 = 1;
void updateLedBufferMode1(){
	// 2 7-SEG LED Landscape
	/* Turn on RED-Landscape (count down from RED -> 0) */
	if (counter1 <= RED){
		led_buffer[0] = (RED - counter1 + 1) / 10;
		led_buffer[1] = (RED - counter1 + 1) % 10;
	}
	/* Turn on GREEN-Landscape (count down from GREEN -> 0) */
	else if (counter1 <= (RED + GREEN)){
		led_buffer[0] = (RED + GREEN - counter1 + 1) / 10;
		led_buffer[1] = (RED + GREEN - counter1 + 1) % 10;
	}
	/* Turn on AMPER-Landscape (count down from AMPER -> 0) */
	else{
		led_buffer[0] = (RED + GREEN + YELLOW - counter1 + 1) / 10;
		led_buffer[1] = (RED + GREEN + YELLOW - counter1 + 1) % 10;
	}
	counter1++;
	/* Return to turn on RED-Landscape */
	if (counter1 > RED + YELLOW + GREEN) counter1 = 1;


	// 2 7-SEG LED Portrait
	/* Turn on GREEN-Portrait (count down from GREEN -> 0) */
	if (counter2 <= GREEN){
		led_buffer[2] = (GREEN - counter2 + 1) / 10;
		led_buffer[3] = (GREEN - counter2 + 1) % 10;
	}
	/* Turn on AMPER-Portrait (count down from AMPER -> 0) */
	else if (counter2 <= (YELLOW + GREEN)){
		led_buffer[2] = (YELLOW + GREEN - counter2 + 1) / 10;
		led_buffer[3] = (YELLOW + GREEN - counter2 + 1) % 10;
	}
	/* Turn on RED-Portrait (count down from RED -> 0) */
	else {
		led_buffer[2] = (RED + GREEN + YELLOW - counter2 + 1) / 10;
		led_buffer[3] = (RED + GREEN + YELLOW - counter2 + 1) % 10;
	}
	counter2++;
	/* Return to turn on GREEN-Portrait */
	if (counter2 > RED + YELLOW + GREEN) counter2 = 1;
}

void updateLedBufferMode2(){
	// Display mode 2
	led_buffer[0] = 0;
	led_buffer[1] = 2;
	// Display value RED
	led_buffer[2] = RED / 10;
	led_buffer[3] = RED % 10;
}

void updateLedBufferMode3(){
	// Display mode 3
	led_buffer[0] = 0;
	led_buffer[1] = 3;
	// Display value YELLOW
	led_buffer[2] = YELLOW / 10;
	led_buffer[3] = YELLOW % 10;
}

void updateLedBufferMode4(){
	// Display mode 4
	led_buffer[0] = 0;
	led_buffer[1] = 4;
	// Display value GREEN
	led_buffer[2] = GREEN / 10;
	led_buffer[3] = GREEN % 10;
}
