/*
 *  Fan Speed Control Library
 *
 *  Created on: May 17, 2020
 *
 *  Author: Coskun ERGAN
 */

#include "fan_control.h"

extern Zone_Error_t Zone_Errors[];
extern Zone_Step_t Zone_Step[];
extern uint8_t Zone_Dedect_State[];
extern Global_Flag_t Flag;
extern uint8_t Zone_Reduction[];

static volatile uint8_t Pwm_Counter = 0;
static volatile uint8_t Pwm_Value[FAN_COUNT] = {0};
static uint8_t Fan_Coff[FAN_COUNT] = {0};
uint8_t last_cooling[FAN_COUNT] = {0};
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
inline void Fan_Control_Tick_Ms(void)
{
    uint8_t i;
    if(Pwm_Counter == 0)
    {
        Pwm_Counter = 20;
    }
    for(i = 0; i < FAN_COUNT; i++)
    {
        if(Pwm_Counter <= Pwm_Value[i])
        {
            switch(i)
            {
                case FAN1:
                    FAN1_RUN();
                    break;
                case FAN2:
                    FAN2_RUN();
                    break;
                case FAN3:
                    FAN3_RUN();
                    break;
            }
        }
        else
        {
            switch(i)
            {
                case FAN1:
                    FAN1_OFF();
                    break;
                case FAN2:
                    FAN2_OFF();
                    break;
                case FAN3:
                    FAN3_OFF();
                    break;
            }
        }
    }
    Pwm_Counter--;
}
/****************************************************************************/
void FanSpeed_Control(FanSpeed_t speed, Fan_t FanX)
{
    switch(speed)
    {
        case FAN_OFF:
            Pwm_Value[FanX] = 0;
            break;
        case FAN_SILENCE:
            Pwm_Value[FanX] = 1;
            break;
        case FAN_LOW:
            Pwm_Value[FanX] = 2;
            break;
        case FAN_MID:
            Pwm_Value[FanX] = 3;
            break;
        case FAN_MAX:
            Pwm_Value[FanX] = 20;
            break;
        default:
            break;
    }
}
/****************************************************************************/
void Add_Fan_Totalizer(Zone_t zoneX, Zone_t zoneY, Fan_t FanX)
{
    uint8_t value = Zone_Step[zoneX] + Zone_Step[zoneY];
    if(value == 0)
    {
        if((Zone_Errors[zoneX] | Zone_Errors[zoneY]) & (OVERHEAT | EX_OVERHEAT | IGBT_OVERHEAT))
        {
            Fan_Coff[FanX] = 16;
        }
        else if(last_cooling[FanX] == 0 && Fan_Coff[FanX])
        {
            last_cooling[FanX] = 1;
            Fan_Coff[FanX] = 16;
        }
    }
#ifdef PAN_DEDECT_ACTIVE
    else if((Zone_Dedect_State[zoneX] | Zone_Dedect_State[zoneY]) && (Flag.System_Pause == RESET))
    {
        last_cooling[FanX] = 0;
        Fan_Coff[FanX] += value;
    }
#else
    else if(Flag.System_Pause == RESET)
    {
        last_cooling[FanX] = 0;
        Fan_Coff[FanX] += value;
    }
#endif
}
/****************************************************************************/
void Fan_Procces(void)
{
    uint8_t i;
    //-----------------------
    Add_Fan_Totalizer(ZONE1, ZONE2, FAN1);
    Add_Fan_Totalizer(ZONE3, ZONE4, FAN2);
    Add_Fan_Totalizer(ZONE5, ZONE5, FAN3);
    //-----------------------
    for(i = 0; i < FAN_COUNT; i++)
    {
        if(Fan_Coff[i] == 0)
        {
            Pwm_Value[i] = 0;
        }
        else if(Fan_Coff[i] <= 16)
        {
            Pwm_Value[i] = 1;
            Fan_Coff[i] -= 1;
        }
        else if((Fan_Coff[i] > 16) && (Fan_Coff[i] <= 32))
        {
            Pwm_Value[i] = 2;
            Fan_Coff[i] -= 2;
        }
        else if((Fan_Coff[i] > 32) && (Fan_Coff[i] <= 64))
        {
            Pwm_Value[i] = 3;
            Fan_Coff[i] -= 4;
        }
        else if(Fan_Coff[i] > 64)
        {
            Pwm_Value[i] = 3;
            Fan_Coff[i] = 64;
        }
    }
    //-----------------------
    for(i = 0; i < NUMBER_OF_ZONE; i++)
    {
        if(Zone_Reduction[i])
        {
            FanSpeed_Control(FAN_MAX, i / 2);
        }
    }
}
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
