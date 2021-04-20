/*
 *  Display Headers
 *
 *  Created on: Apr 25, 2020
 *
 *  Author: Coskun ERGAN
 */

#ifndef __DISPLAY_H
#define __DISPLAY_H

#include "USER_PROGRAM.H"

typedef enum
{
    DISPLAY_A = 0,
    DISPLAY_B,
    DISPLAY_C,
    DISPLAY_D,
    DISPLAY_E,
    DISPLAY_TIME_LOW,
    DISPLAY_TIME_HIGH,
    NUMBEROFDISPLAY,
} Display_t;

typedef enum
{
    WARM_MIN_ICON=0,
    WARM_MID_ICON,
    WARM_MAX_ICON,
    BRIDGE_ICON,
    TIMER_ICON
} Icon_t;

typedef enum
{
    _0=0,
    _1,
    _2,
    _3,
    _4,
    _5,
    _6,
    _7,
    _8,
    _9,
    _A,
    _B,
    _C,
    _D,
    _E,
    _F,
    _MINUS,
    _EQUAL,
    _L,
    _o,
    _P,
    _R,
    _U,
    __,
    _H,
    _BRIDGE,
    _WARM,    
    _NULL
}Character_t;

#define DISPLAY_ZONE(x)  (x+2)

#define seg_a	0
#define seg_b	1
#define seg_c	2
#define seg_d	7
#define seg_e	6
#define seg_f	5
#define seg_g	4
#define seg_db  3
#define dbit(x)  (1<<x)

void DelayMs(volatile uint8_t t);
void Display_Refresh(void);
void Display_Time_Tick(void);
void PowerOn_Display_Full(void);

void Display_CharacterWrite(Display_t sel, Character_t value);
void Display_DotPointWrite(Display_t sel, bool dot_point);
void Display_BarWrite(Display_t sel, uint8_t value);
void Display_IconWrite(Display_t sel, Icon_t icon, bool value);
void Display_ContrastWrite(Display_t sel, uint8_t value);

#endif
