/*
 *  Inflow Pwm Control Library
 *
 *  Created on: Sep 01, 2020
 *
 *  Author: Coskun ERGAN
 */

#include "inflow_control.h"

#ifdef CN4_INFLOW

volatile static uint8_t CurrentLevel=0;
volatile static uint8_t Value=0;
volatile static uint8_t Count=0;
volatile static uint16_t SoftStart=0;
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
void Inflow_Pwm_Tick(void)
{
	if(SoftStart)
	{
		SoftStart--;
		INFLOW_PWM=1;	
	}
	else
	{
		Count++;
		if(Count > 125)
		{
			Count=0;	
		}
		
		if(Count >= Value)
		{
			INFLOW_PWM=0;	
		}
		else
		{
			if(INFLOW_PWM)
			{
				INFLOW_PWM=0;	
			}
			else
			{
				INFLOW_PWM=1;
			}	
		}	
	}		
}
/****************************************************************************/
void Inflow_SwitchLevel(void)
{
	INFLOW_ON_OFF=1;
	switch(CurrentLevel)
	{
		default:		
		case INFLOW_OFF:
			INFLOW_ON_OFF=0;
			INFLOW_PWM=0;
			SoftStart=0;
			Value=0;			
		break;
		case INFLOW_LEVEL_1:		
		   	Value=7;	
		break;
		case INFLOW_LEVEL_2:
			Value=10;	
		break;
		case INFLOW_LEVEL_3:
			Value=11;	
		break;	
		case INFLOW_LEVEL_4:
			Value=12;	
		break;	
		case INFLOW_LEVEL_5:
			Value=16;	
		break;		
		case INFLOW_LEVEL_P:
			Value=125;	
		break;			
	}
}
/****************************************************************************/
void Inflow_Increase(void)
{	
 	if(CurrentLevel==INFLOW_OFF)
	{
		SoftStart=2000;		
	}
	if(CurrentLevel !=INFLOW_LEVEL_P)
	{
		CurrentLevel++;	
	}
	Inflow_SwitchLevel();
}
/****************************************************************************/
void Inflow_Decrease(void)
{	
 	if(CurrentLevel != INFLOW_OFF)
	{
		CurrentLevel--;	
	}
	Inflow_SwitchLevel();
}
/****************************************************************************/
void Inflow_Shutdown(void)
{
	CurrentLevel=INFLOW_OFF;
	Inflow_SwitchLevel();
}
/****************************************************************************/
uint8_t Inflow_GetLevel(void)
{
	return CurrentLevel;
}
#endif
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
