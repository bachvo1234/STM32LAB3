/*
 * fsm_autumatic.c
 *
 *  Created on: Nov 5, 2025
 *      Author: Admin
 */

#include "fsm_automatic.h"

void fsm_automatic_run() {
	switch (status) {
	case INIT:
		status = RED_GREEN;
		setTimer(0, TIME_GREEN);
		break;
	case RED_GREEN:
		value = timer_counter[0] + TIME_YELLOW / 10;
		value1 = timer_counter[0];
		HAL_GPIO_WritePin(GPIOA, YELLOW_Pin | GREEN_Pin | RED_OP_Pin | YELLOW_OP_Pin, 1);
		HAL_GPIO_WritePin(GPIOA, RED_Pin | GREEN_OP_Pin, 0);
		if (isTimerExpired(0) == 1) {
			status = RED_YELLOW;
			setTimer(0, TIME_YELLOW);
		}
		if (isButtonPressed(0) == 1) {
			status = MOD_RED;
			clearAllClock();
			value = TIME_RED / 10;
			value1 = 200;
			setTimer(0, 500);
		}
		else if (isButtonPressed(1) == 1 || isButtonPressed(2) == 1) {}
		break;
	case RED_YELLOW:
		value = timer_counter[0];
		value1 = timer_counter[0];
		HAL_GPIO_WritePin(GPIOA, YELLOW_Pin | GREEN_Pin | RED_OP_Pin | GREEN_OP_Pin, 1);
		HAL_GPIO_WritePin(GPIOA, RED_Pin | YELLOW_OP_Pin, 0);
		if (isTimerExpired(0) == 1) {
			status = GREEN_RED;
			setTimer(0, TIME_GREEN);
		}
		if (isButtonPressed(0) == 1) {
			status = MOD_RED;
			clearAllClock();
			value = TIME_RED / 10;
			value1 = 200;
			setTimer(0, 500);
		}
		else if (isButtonPressed(1) == 1 || isButtonPressed(2) == 1) {}
		break;
	case GREEN_RED:
		value = timer_counter[0];
		value1 = timer_counter[0] + TIME_YELLOW / 10;
		HAL_GPIO_WritePin(GPIOA, RED_Pin | YELLOW_Pin | YELLOW_OP_Pin | GREEN_OP_Pin, 1);
		HAL_GPIO_WritePin(GPIOA, GREEN_Pin | RED_OP_Pin, 0);
		if (isTimerExpired(0) == 1) {
			status = YELLOW_RED;
			setTimer(0, TIME_YELLOW);
		}
		if (isButtonPressed(0) == 1) {
			value = TIME_RED / 10;
			value1 = 200;
			status = MOD_RED;
			clearAllClock();
			setTimer(0, 500);
		}
		else if (isButtonPressed(1) == 1 || isButtonPressed(2) == 1) {}
		break;
	case YELLOW_RED:
		value = timer_counter[0];
		value1 = timer_counter[0];
		HAL_GPIO_WritePin(GPIOA, RED_Pin | GREEN_Pin | YELLOW_OP_Pin | GREEN_OP_Pin, 1);
		HAL_GPIO_WritePin(GPIOA, YELLOW_Pin | RED_OP_Pin, 0);
		if (isTimerExpired(0) == 1) {
			status = RED_GREEN;
			setTimer(0, TIME_GREEN);
		}
		if (isButtonPressed(0) == 1) {
			value = TIME_RED / 10;
			value1 = 200;
			status = MOD_RED;
			clearAllClock();
			setTimer(0, 500);
		}
		else if (isButtonPressed(1) == 1 || isButtonPressed(2) == 1) {}
		break;
	default:
		break;
	}
}
