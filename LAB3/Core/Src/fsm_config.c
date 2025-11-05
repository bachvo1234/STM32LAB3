/*
 * fsm_config.c
 *
 *  Created on: Nov 5, 2025
 *      Author: Admin
 */

#include "fsm_config.h"
int TIME_RED_tmp = 0;
int TIME_AMBER_tmp = 0;
int TIME_GREEN_tmp = 0;
void fsm_config_run(){
	switch(status){
	case MOD_RED:
		if (isTimerExpired(0) == 1) {
			HAL_GPIO_TogglePin(GPIOA, RED_Pin | RED_OP_Pin);
			setTimer(0, 500);
		}
		if (isButtonPressed(1) == 1) {
			value = (value >= 9900) ? 100 : value + 100;
		}
		else if (isButtonPressed(2) == 1) {
			TIME_RED_tmp = value;
		}
		else if (isButtonPressed(0) == 1) {
			status = MOD_AMBER;
			clearAllClock();
			value = TIME_YELLOW / 10;
			value1 = 300;
			setTimer(0, 500);
		}
		break;
	case MOD_AMBER:
		if (isTimerExpired(0) == 1) {
			HAL_GPIO_TogglePin(GPIOA, YELLOW_Pin | YELLOW_OP_Pin);
			setTimer(0, 500);
		}

		if (isButtonPressed(1) == 1) {
			value = (value >= 9900) ? 100 : value + 100;
		}
		else if (isButtonPressed(2) == 1) {
			TIME_AMBER_tmp = value;
		}
		else if (isButtonPressed(0) == 1) {
			status = MOD_GREEN;
			clearAllClock();
			value = TIME_GREEN / 10;
			value1 = 400;
			setTimer(0, 500);
		}
		break;
	case MOD_GREEN:
		if (isTimerExpired(0) == 1) {
			HAL_GPIO_TogglePin(GPIOA, GREEN_Pin | GREEN_OP_Pin);
			setTimer(0, 500);
		}

		if (isButtonPressed(1) == 1) {
			value = (value >= 9900) ? 100 : value + 100;
		}
		else if (isButtonPressed(2) == 1) {
			TIME_GREEN_tmp = value;
			if (TIME_GREEN_tmp + TIME_AMBER_tmp == TIME_RED_tmp) {
				TIME_GREEN = TIME_GREEN_tmp * 10;
				TIME_YELLOW = TIME_AMBER_tmp * 10;
				TIME_RED = TIME_RED_tmp * 10;
			}
		}
		else if (isButtonPressed(0) == 1) {
			status = RED_GREEN;
			setTimer(0, TIME_GREEN);
		}
		break;
	default:
		break;
	}
}
