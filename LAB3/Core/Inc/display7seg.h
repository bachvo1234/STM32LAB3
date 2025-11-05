/*
 * display7seg.h
 *
 *  Created on: Nov 5, 2025
 *      Author: Admin
 */

#ifndef INC_DISPLAY7SEG_H_
#define INC_DISPLAY7SEG_H_

#include "global.h"

void display7SEG(int num);
void update7SEG(int index);
void updateClockBuffer();
void clearAllClock();

#endif /* INC_DISPLAY7SEG_H_ */
