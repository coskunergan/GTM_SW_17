/*
 *  Led Pwm Control Headers
 *
 *  Created on: Aug 14, 2020
 *
 *  Author: Coskun ERGAN
 */

#ifndef __LED_PWM_H
#define __LED_PWM_H

#include "USER_PROGRAM.H"

void Led_Pwm_Ms_Tick(void);
void Led_Pwm_Set(Zone_t zone, uint8_t onoff);

#endif 