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

static const uint8_t TouchKey_Table_D[] =
{
    KEY_INC,
    KEY_DEC,
    KEY_PAUSE,
    KEY_ON_OFF,
    KEY_LOCK,
    KEY_WARM_D,
    KEY_SD0,
    KEY_SD1,
    KEY_SD3,
    KEY_SD5,
    KEY_SD7,
    KEY_SD9,
    KEY_SDA,
    KEY_BRIDGED,
    0,
    0,
};

static const uint8_t TouchKey_Table_AB[] =
{
    0, // bridge B
    KEY_SBA,
    KEY_SB9,
    KEY_SB7,
    KEY_SB5,
    KEY_SB3,
    KEY_SB1,
    KEY_SB0,
    KEY_WARM_B,
    KEY_BRIDGEA,
    KEY_SAA,
    KEY_SA9,
    KEY_SA7,
    KEY_SA5,
    KEY_SA3,
    KEY_SA1,    
    KEY_SA0,
    KEY_WARM_A
};

static const uint8_t TouchKey_Table_EC[] =
{
    0, // bridge C
    KEY_SCA,
    KEY_SC9,
    KEY_SC7,
    KEY_SC5,
    KEY_SC3,
    KEY_SC1,
    KEY_SC0,
    KEY_WARM_C,
    0, // bridge E
    KEY_SEA,
    KEY_SE9,
    KEY_SE7,
    KEY_SE5,
    KEY_SE3,
    KEY_SE1,
    KEY_SE0,
    KEY_WARM_E
};

void System_TickMs(void);
void System_Initalize(void);
void System_Shutdown(void);
void Key_Procces(void);

#endif