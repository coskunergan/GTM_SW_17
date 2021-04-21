/*
 *  Fan Speed Control Headers
 *
 *  Created on: May 17, 2020
 *
 *  Author: Coskun ERGAN
 */

#ifndef __FAN_CONTROL_H
#define __FAN_CONTROL_H

#include "USER_PROGRAM.H"

typedef enum 
{	
	FAN_OFF,
	FAN_SILENCE,	
	FAN_LOW,
	FAN_MID,
	FAN_MAX
}FanSpeed_t;

typedef enum 
{
	FAN1=0,
	FAN2,	
	FAN3,	
	FAN_COUNT
}Fan_t;

inline void Fan_Control_Tick_Ms(void);
void FanSpeed_Control(FanSpeed_t speed, Fan_t FanX);
void Fan_Procces(void);

#endif 