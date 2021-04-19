/*
 *  IRDA RC5 Protochole Pwm Control Library
 *
 *  Created on: Dec 2, 2020
 *
 *  Author: Coskun ERGAN
 */

#include "irda.h"

#ifdef IRDA_CONTROL_ACTIVE
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
void Delay25Us(void)
{
    volatile uint8_t t = 1;
    _nop();
    _nop();
    _nop();
    //_nop();
    //_nop();
    while(t--);
}
/****************************************************************************/
void DelayUs(volatile uint16_t us)
{
    us = us / 10;
    while(us--)
    {
        Delay25Us();
    }
}
/****************************************************************************/
void Send_Active_Bit_Us(volatile uint16_t us)
{
    us = us / 13;
    while(us--)
    {
        IRDA_PIN = !IRDA_PIN; //~38KHz
        Delay25Us();
    }
    IRDA_PIN = 0;
}
/****************************************************************************/
void Send_Start_Bit(void)
{
    Send_Active_Bit_Us(9000);
    DelayUs(4300);
}
/****************************************************************************/
void Send_High_Bit(void)
{
    Send_Active_Bit_Us(560);// ~560us 
    DelayUs(1575);// ~1690us 
}
/****************************************************************************/
void Send_Low_Bit(void)
{
    Send_Active_Bit_Us(560);// ~560us 
    DelayUs(420); // ~560us
}
/****************************************************************************/
void Irda_Send(Irda_Button_t button)
{
    uint32_t buffer = 0;
    uint8_t i;

    switch(button)
    {
        case LIGHT:
            buffer = 0x00FFE21D;
            break;
        case POWER_OFF:
            buffer = 0x00FFA25D;
            break;
        case DECREASE:
            buffer = 0x00FFE01F;
            break;
        case INCREASE:
            buffer = 0x00FF906F;
            break;
        default:
            break;
    }
    //disableinterrupt();
    Send_Start_Bit();
    for(i = 0; i < 32; i++)
    {
        if((buffer & 0x80000000) == 0x0)
        {
            Send_Low_Bit();
        }
        else
        {
            Send_High_Bit();
        }
        buffer <<= 1;
    }
    Send_Low_Bit();	// Stop bit
    //enableinterrupt();	
}
#endif
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
