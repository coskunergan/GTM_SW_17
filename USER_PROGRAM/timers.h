/*
 *  Timers Control Headers
 *
 *  Created on: May 24, 2020
 *
 *  Author: Coskun ERGAN
 */

#ifndef __TIMERS_H
#define __TIMERS_H

#include "USER_PROGRAM.H"

typedef enum 
{	
	timer_group(BOOST_TIMER),	
	timer_group(PAN_TIMER),
	timer_group(COMMUNICATIN_TIMER),
	timer_group(POWER_REDUCTION_TIMER),		
	timer_group(ALARM_TIMER), 
	FREE_ALARM_TIMER, // releated of alarm_timer			
	ALARM_TONE_TIMER,
	SYSTEM_OFF_TIMER,	
	MENU_TIMEOUT_TIMER,	
	UART_PROCCES_TIMER,	
	SECOND_PROCCES_TIMER,	
	DISPLAY_CLEAR_TIMER,
	ZONE_STATE_PROCCES_TIMER,	
	DISPLAY_FLIP_TIMER,
    KEY_LONG_PRESS_TIMER,			
	MULTI_KEY_PRESS_TIMER,
	FAST_KEY_TIMER,
	POWER_LIMIT_PROCCES_TIMER,
	TIME_DISPLAY_PROCCES_TIMER,
	IRDA_PROCCES_TIMER,
	SYSTEM_SAFETY_TIMER,			
	BRIDGE_ACTIVATE_TIMER,
	KEY_SEARCH_TIMER,		
	NUMBER_OF_TIMER
}Timers_t;

void Timers_Ms_Tick(void);
void Procces_Scheduled_Timer(void);
void Start_Timer(Timers_t timer_id, uint16_t delay);
void Stop_Timer(Timers_t timer_id);
void Stop_All_Timers(void);
void Event_Scheduled_Timer(Timers_t timer_id);
FlagStatus_t Is_Timer_Active(Timers_t timer_id);
uint16_t Get_Timer_Elapsed(Timers_t timer_id);

#endif 