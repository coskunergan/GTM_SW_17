/*
 *  Oven/Zone Management Control Library
 *
 *  Created on: Dec 6, 2020
 *
 *  Author: Coskun ERGAN
 */

#ifndef __MANAGEMENT_H
#define __MANAGEMENT_H

#include "USER_PROGRAM.H"

#define System_Procces() \
    Procces_Uart();\
    Procces_Scheduled_Timer();\
    Key_Procces();\


static const uint8_t TouchKey_Table[] =
{
    0,              //0 no touch key
    0,              //1
    KEY_WARM_B,     //2
    KEY_SB0,        //3
    KEY_SB1,        //4
    0,              //5
    0,              //6
    KEY_SB3,        //7
    KEY_SB5,        //8
    KEY_SB7,        //9
    KEY_SB9,        //10
    KEY_SBA,        //11
    KEY_LOCK,       //12
    0,              //13
    KEY_ON_OFF,     //14
    KEY_PAUSE,      //15
    KEY_WARM_C,     //16
    KEY_SC0,        //17
    KEY_SC1,        //18
    KEY_SC3,        //19
    KEY_SC5,        //20
    0,              //21
    0,              //22
    KEY_SC7,        //23
    KEY_SC9,        //24
    0,              //25
    KEY_SCA,        //26
    KEY_DEC,        //27
    KEY_INC,        //28
    KEY_TIMER,      //29
    KEY_LOCK,       //30
    0,              //31
    KEY_IGNORE,     //32
    KEY_SAA,        //33
    KEY_SA9,        //34
    KEY_SA7,        //35
    KEY_SA5,        //36
    KEY_SA3,        //37
    KEY_SA1,        //38
    KEY_SA0,        //39
    KEY_WARM_A,     //40
    KEY_IGNORE,     //41
    KEY_SDA,        //42
    KEY_SD9,        //43
    KEY_SD7,        //44
    KEY_SD5,        //45
    KEY_SD3,        //46
    KEY_SD1,        //47
    KEY_SD0,        //48
    KEY_WARM_D,     //49
    KEY_SA2,        //50
    KEY_SA4,        //51
    KEY_SA6,        //52
    KEY_SA8,        //53
    KEY_SB2,        //54
    KEY_SB4,        //55
    KEY_SB6,        //56
    KEY_SB8,        //57
    KEY_SC2,        //58
    KEY_SC4,        //59
    KEY_SC6,        //60
    KEY_SC8,        //61
    KEY_SD2,        //62
    KEY_SD4,        //63
    KEY_SD6,        //64
    KEY_SD8,        //65
    KEY_FAIL,       //66
    KEY_VERSION     //67   
};

void System_TickMs(void);
void System_Initalize(void);
void System_Shutdown(void);
void Key_Procces(void);

#endif