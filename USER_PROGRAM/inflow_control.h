/*
 *  Inflow Pwm Control Headers
 *
 *  Created on: Sep 01, 2020
 *
 *  Author: Coskun ERGAN
 */

#ifndef __INFLOW_CONTROL_H
#define __INFLOW_CONTROL_H

#include "USER_PROGRAM.H"

typedef enum 
{	
	INFLOW_OFF=0,
	INFLOW_LEVEL_1,	
	INFLOW_LEVEL_2,	
	INFLOW_LEVEL_3,	
	INFLOW_LEVEL_4,	
	INFLOW_LEVEL_5,	
	INFLOW_LEVEL_P
}Inflow_t;

#define OVERTURN_PERIOD_MS 2000
#define PWM_DUTY_RATIO  10

void Inflow_Pwm_Tick(void);
void Inflow_Increase(void);
void Inflow_Decrease(void);
void Inflow_Shutdown(void);
uint8_t Inflow_GetLevel(void);


#endif 