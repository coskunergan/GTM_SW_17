/*
 *  Led Pwm Control Library
 *
 *  Created on: Aug 14, 2020
 *
 *  Author: Coskun ERGAN
 */

#include "led_pwm.h"

#ifdef CN4_LED_PWM

volatile static uint8_t Value=0;
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
void Led_Pwm_Ms_Tick(void)
{
	uint8_t i=0x8;
	PWM_595_DTA=1;
	while(i)
	{		
		if((Value & i)==0)
		{
			PWM_595_DTA=0;	
		}				
		PWM_595_CLK=1;
		i>>=1;		
		PWM_595_DTA=1;		
		PWM_595_CLK=0;			
	}
	PWM_595_DTA=0;	
}
/****************************************************************************/
void Led_Pwm_Set(Zone_t zone, uint8_t onoff)
{
	switch(zone)	
	{
		case ZONE1:
			Value&=0xFE;
			Value|=onoff<<0;
		break;
		case ZONE2:
			Value&=0xFD;
			Value|=onoff<<1;		
		break;
		case ZONE3:
			Value&=0xFB;
			Value|=onoff<<2;		
		break;
		case ZONE4:
			Value&=0xF7;
			Value|=onoff<<3;		
		break;
		default:
		break;						
	}
}
#endif
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
