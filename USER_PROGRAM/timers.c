/*
 *  Timers Control Library
 *
 *  Created on: May 24, 2020
 *
 *  Author: Coskun ERGAN
 */

#include "timers.h"

#define TIMER_OFF_VALUE 0xFFFF

volatile static uint16_t timers_100ms_tick = 0;
volatile static uint16_t timers[NUMBER_OF_TIMER];
volatile static uint8_t timer_prescaler = 0;
volatile static FlagStatus_t timer_event = RESET;
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
inline void Timers_Ms_Tick(void)
{
    timer_prescaler++;
    if(timer_prescaler > 100)
    {
        timer_prescaler = 0;
        timer_event = SET;
    }
}
/****************************************************************************/
inline void Procces_Scheduled_Timer(void)
{
    Timers_t t;

    if(timer_event == SET)
    {
        for(t = 0; t < NUMBER_OF_TIMER; t++)
        {
            if(timers[t] == timers_100ms_tick)
            {
                timers[t] = TIMER_OFF_VALUE;
                Event_Scheduled_Timer(t);
                return;
            }
        }
        timer_event = RESET;
        timers_100ms_tick++;
        if(timers_100ms_tick == 60000)// max delay 6000 min
        {
            timers_100ms_tick = 0;
        }
    }
}
/****************************************************************************/
void Start_Timer(Timers_t timer_id, uint16_t delay)
{
    uint32_t temp = (timers_100ms_tick + delay);

    if(60000 > temp)
    {
        timers[timer_id] = temp;
    }
    else
    {
        timers[timer_id] = delay - (60000 - timers_100ms_tick);
    }
}
/****************************************************************************/
inline void Stop_Timer(Timers_t timer_id)
{
    timers[timer_id] = TIMER_OFF_VALUE;
}
/****************************************************************************/
FlagStatus_t Is_Timer_Active(Timers_t timer_id)
{
    if(timers[timer_id] == TIMER_OFF_VALUE)
    {
        return RESET;
    }
    return SET;
}
/****************************************************************************/
void Stop_All_Timers(void)
{
    uint8_t t;

    for(t = 0; t < NUMBER_OF_TIMER; t++)
    {
        timers[t] = TIMER_OFF_VALUE;
    }
}
/****************************************************************************/
uint16_t Get_Timer_Elapsed(Timers_t timer_id)
{
    if(timers[timer_id] != TIMER_OFF_VALUE)
    {
        if(timers_100ms_tick <= timers[timer_id])
        {
            return (timers[timer_id] - timers_100ms_tick);
        }
        return ((60000 - timers_100ms_tick) + timers[timer_id]);
    }
    return TIMER_OFF_VALUE;
}
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
