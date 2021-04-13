/*
 *  IRDA RC5 Protochole Pwm Control Header
 *
 *  Created on: Dec 2, 2020
 *
 *  Author: Coskun ERGAN
 */

#ifndef __IRDA_H
#define __IRDA_H

#include "USER_PROGRAM.H"

typedef enum 
{	
	LIGHT=0,	
	POWER_OFF,
	DECREASE,
	INCREASE
}Irda_Button_t;

void Irda_Send(Irda_Button_t button);

#endif 