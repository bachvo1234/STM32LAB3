/*
 * display7seg.c
 *
 *  Created on: Nov 5, 2025
 *      Author: Admin
 */


#include "display7SEG.h"

int index_led = 0;
int led_buffer[4];

void display7SEG(int num) {
	switch (num) {
	case 0:
		HAL_GPIO_WritePin(GPIOB, seg_a | seg_b | seg_c | seg_d | seg_e | seg_f, 0);
		HAL_GPIO_WritePin(GPIOB, seg_g, 1);
		break;
	case 1:
		HAL_GPIO_WritePin(GPIOB, seg_b | seg_c, 0);
		HAL_GPIO_WritePin(GPIOB, seg_a | seg_d | seg_e | seg_f | seg_g, 1);
		break;
	case 2:
		HAL_GPIO_WritePin(GPIOB, seg_a | seg_b | seg_d | seg_e | seg_g, 0);
		HAL_GPIO_WritePin(GPIOB, seg_c | seg_f, 1);
		break;
	case 3:
		HAL_GPIO_WritePin(GPIOB, seg_a | seg_b | seg_c | seg_d | seg_g, 0);
		HAL_GPIO_WritePin(GPIOB, seg_e | seg_f, 1);
		break;
	case 4:
		HAL_GPIO_WritePin(GPIOB, seg_b | seg_c | seg_f | seg_g, 0);
		HAL_GPIO_WritePin(GPIOB, seg_a | seg_d | seg_e, 1);
		break;
	case 5:
		HAL_GPIO_WritePin(GPIOB, seg_a | seg_c | seg_d | seg_f | seg_g, 0);
		HAL_GPIO_WritePin(GPIOB, seg_b | seg_e, 1);
		break;
	case 6:
		HAL_GPIO_WritePin(GPIOB, seg_a | seg_c | seg_d | seg_e | seg_f | seg_g, 0);
		HAL_GPIO_WritePin(GPIOB, seg_b, 1);
		break;
	case 7:
		HAL_GPIO_WritePin(GPIOB, seg_a | seg_b | seg_c, 0);
		HAL_GPIO_WritePin(GPIOB, seg_d | seg_e | seg_f | seg_g, 1);
		break;
	case 8:
		HAL_GPIO_WritePin(GPIOB, seg_a | seg_b | seg_c | seg_d | seg_e | seg_f | seg_g, 0);
		break;
	case 9:
		HAL_GPIO_WritePin(GPIOB, seg_a | seg_b | seg_c | seg_d | seg_f | seg_g, 0);
		HAL_GPIO_WritePin(GPIOB, seg_e, 1);
		break;
	}
}


void update7SEG(int index){
    switch (index){
        case 0:
        	HAL_GPIO_WritePin(GPIOA, EN1| EN2| EN3, 1);
            HAL_GPIO_WritePin(GPIOA, EN0, 0);
            display7SEG(led_buffer[0]);
            break;
        case 1:
        	HAL_GPIO_WritePin(GPIOA, EN0| EN2| EN3, 1);
        	HAL_GPIO_WritePin(GPIOA, EN1, 0);
			display7SEG(led_buffer[1]);
            break;
        case 2:
        	HAL_GPIO_WritePin(GPIOA, EN0| EN1| EN3, 1);
        	HAL_GPIO_WritePin(GPIOA, EN2, 0);
			display7SEG(led_buffer[2]);
            break;
        case 3:
        	HAL_GPIO_WritePin(GPIOA, EN0| EN1| EN2, 1);
        	HAL_GPIO_WritePin(GPIOA, EN3, 0);
			display7SEG(led_buffer[3]);
            break;
        default:
            break;
    }
}

void updateClockBuffer() {
    led_buffer[0] = value / 1000;
    led_buffer[1] = (value / 100) % 10;
    led_buffer[2] = value1 / 1000;
    led_buffer[3] = (value1 / 100) % 10;
}

void clearAllClock() {
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_All, 1);
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_All, 1);
}
