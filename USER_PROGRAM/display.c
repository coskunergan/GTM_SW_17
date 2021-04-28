/*
 *  Display Library
 *
 *  Created on: Apr 19, 2020
 *
 *  Author: Coskun ERGAN
 */

#include "display.h"

#define BIT_DELAY_TIME 20
#define PARITY_BIT_DELAY_OFFSET 3
#define START_BIT_DELAY_OFFSET 2
#define STOP_BIT_DELAY_OFFSET 2

#define CLOCK_DELAY_TIME 38

#define HIGH_CONTRAST_CMD  0xBA
#define LOW_CONTRAST_CMD  0x86

const uint8_t Display_Char_Table[] =
{
    (dbit(seg_a) | dbit(seg_b) | dbit(seg_c) | dbit(seg_d) | dbit(seg_e) | dbit(seg_f)), // 0
    (dbit(seg_b) | dbit(seg_c)), // 1
    (dbit(seg_a) | dbit(seg_b) | dbit(seg_d) | dbit(seg_e) | dbit(seg_g)), // 2
    (dbit(seg_a) | dbit(seg_b) | dbit(seg_c) | dbit(seg_d) | dbit(seg_g)), // 3
    (dbit(seg_b) | dbit(seg_c) | dbit(seg_f) | dbit(seg_g)), // 4
    (dbit(seg_a) | dbit(seg_c) | dbit(seg_d) | dbit(seg_f) | dbit(seg_g)), // 5
    (dbit(seg_a) | dbit(seg_c) | dbit(seg_d) | dbit(seg_e) | dbit(seg_f) | dbit(seg_g)), // 6
    (dbit(seg_a) | dbit(seg_b) | dbit(seg_c) | dbit(seg_f)), // 7
    (dbit(seg_a) | dbit(seg_b) | dbit(seg_c) | dbit(seg_d) | dbit(seg_e) | dbit(seg_f) | dbit(seg_g)), // 8
    (dbit(seg_a) | dbit(seg_b) | dbit(seg_c) | dbit(seg_d) | dbit(seg_f) | dbit(seg_g)), // 9
    (dbit(seg_a) | dbit(seg_b) | dbit(seg_c) | dbit(seg_e) | dbit(seg_f) | dbit(seg_g)), // A
    (dbit(seg_c) | dbit(seg_d) | dbit(seg_e) | dbit(seg_f) | dbit(seg_g)), // B
    (dbit(seg_a) | dbit(seg_d) | dbit(seg_e) | dbit(seg_f)), // C
    (dbit(seg_b) | dbit(seg_c) | dbit(seg_d) | dbit(seg_e) | dbit(seg_g)), // D
    (dbit(seg_a) | dbit(seg_d) | dbit(seg_e) | dbit(seg_f) | dbit(seg_g)), // E
    (dbit(seg_a) | dbit(seg_e) | dbit(seg_f) | dbit(seg_g)), // F
    (dbit(seg_g)),// -
    (dbit(seg_d) | dbit(seg_g)), // =
    (dbit(seg_d) | dbit(seg_e) | dbit(seg_f)), // L
    (dbit(seg_c) | dbit(seg_d) | dbit(seg_e) | dbit(seg_g)), // o
    (dbit(seg_a) | dbit(seg_b) | dbit(seg_e) | dbit(seg_f) | dbit(seg_g)), // P
    (dbit(seg_e) | dbit(seg_g)), // R
    (dbit(seg_b) | dbit(seg_d) | dbit(seg_f) | dbit(seg_g)), // U
    (dbit(seg_d)),// _
    (dbit(seg_b) | dbit(seg_c) | dbit(seg_e) | dbit(seg_f) | dbit(seg_g)), // H
    (dbit(seg_a) | dbit(seg_b) | dbit(seg_c) | dbit(seg_e) | dbit(seg_f)), // Bridge
    (dbit(seg_c) | dbit(seg_d) | dbit(seg_e)), // WARM u
    0  // ' ' off
};
const uint8_t Bar_Display_Table[11][2] =
{
    {0x00, 0x00},
    {0x80, 0x00},
    {0xC0, 0x00},
    {0xE0, 0x00},
    {0xF0, 0x00},
    {0xF8, 0x00},
    {0xF8, 0x01},
    {0xF8, 0x03},
    {0xF8, 0x07},
    {0xF8, 0x87},
    {0xF8, 0xC7},
};
const uint8_t Warn_Icon_Table[3] =
{
    0x04,
    0x02,
    0x01
};
uint8_t videoRamOven[NUMBER_OF_ZONE][6];
uint8_t videoRamOven_Contranst[NUMBER_OF_ZONE];
/*************************************************************************/
/*************************************************************************/
/*************************************************************************/
void Delay_Xus(volatile uint8_t t)
{
    while(t)
    {
        t--;
    }
}
/*************************************************************************/
void DelayMs(volatile uint8_t t)
{
    while(t)
    {
        t--;
        Delay_Xus(250);
        Delay_Xus(250);
        Delay_Xus(250);
        Delay_Xus(150);
    }
}
/*************************************************************************/
void PowerOn_Display_Full(void)
{
    videoRamOven[0][1] = 0xFF;
    videoRamOven[0][2] = 0xFF;
    videoRamOven[0][3] = 0xF7;

    videoRamOven[1][1] = 0xFF;
    videoRamOven[1][2] = 0xFF;
    videoRamOven[1][3] = 0xF7;

    videoRamOven[2][1] = 0xFF;
    videoRamOven[2][2] = 0xFF;
    videoRamOven[2][3] = 0xF7;

    videoRamOven[3][1] = 0xFF;
    videoRamOven[3][2] = 0xFF;
    videoRamOven[3][3] = 0xF7;
    videoRamOven[3][4] = 0xFF;
    videoRamOven[3][5] = 0xFF;

    videoRamOven[4][1] = 0xFF;
    videoRamOven[4][2] = 0xFF;
    videoRamOven[4][3] = 0xF7;

    videoRamOven_Contranst[0] = HIGH_CONTRAST_CMD;
    videoRamOven_Contranst[1] = HIGH_CONTRAST_CMD;
    videoRamOven_Contranst[2] = HIGH_CONTRAST_CMD;
    videoRamOven_Contranst[3] = HIGH_CONTRAST_CMD;
    videoRamOven_Contranst[4] = HIGH_CONTRAST_CMD;
}
/*************************************************************************/
void Display_DotPointWrite(Display_t sel, bool dot_point)
{
    if(sel == DISPLAY_TIME_LOW)
    {
        videoRamOven[3][5] &= ~dbit(seg_db);
        if(dot_point)
        {
            videoRamOven[3][5] |= dbit(seg_db);
        }
    }
    else if(sel == DISPLAY_TIME_HIGH)
    {
        videoRamOven[3][4] &= ~dbit(seg_db);
        if(dot_point)
        {
            videoRamOven[3][4] |= dbit(seg_db);
        }
    }
    else
    {
        videoRamOven[sel][1] &= ~dbit(seg_db);
        if(dot_point)
        {
            videoRamOven[sel][1] |= dbit(seg_db);
        }
    }
}
/****************************************************************************/
void Display_CharacterWrite(Display_t sel, Character_t value)
{
    if(sel == DISPLAY_TIME_LOW)
    {
        videoRamOven[3][5] = Display_Char_Table[value];
    }
    else if(sel == DISPLAY_TIME_HIGH)
    {
        videoRamOven[3][4] = Display_Char_Table[value];
    }
    else
    {
        videoRamOven[sel][1] = Display_Char_Table[value];
    }
}
/****************************************************************************/
void Display_BarWrite(Display_t sel, uint8_t value)
{
    videoRamOven[sel][2] &= ~Bar_Display_Table[10][0];
    videoRamOven[sel][3] &= ~Bar_Display_Table[10][1];
    videoRamOven[sel][2] |= Bar_Display_Table[value][0];
    videoRamOven[sel][3] |= Bar_Display_Table[value][1];
}
/****************************************************************************/
void Display_IconWrite(Display_t sel, Icon_t icon, bool value)
{
    switch(icon)
    {
        case  WARM_MIN_ICON:
        case  WARM_MID_ICON:
        case  WARM_MAX_ICON:
            videoRamOven[sel][2] &= ~Warn_Icon_Table[icon];
            if(value)
            {
                videoRamOven[sel][2] |= Warn_Icon_Table[icon];
            }
            break;
        case  BRIDGE_ICON:
            videoRamOven[sel][3] &= ~0x10;
            if(value)
            {
                videoRamOven[sel][3] |= 0x10;
            }
            break;
        case  TIMER_ICON:
            videoRamOven[sel][3] &= ~0x20;
            if(value)
            {
                videoRamOven[sel][3] |= 0x20;
            }
            break;
    }
}
/****************************************************************************/
void Display_ContrastWrite(Display_t sel, uint8_t value)
{
    switch(value)
    {
        case 0:
            videoRamOven_Contranst[sel] = 0;
            break;
        case 1:
            videoRamOven_Contranst[sel] = LOW_CONTRAST_CMD;
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            videoRamOven_Contranst[sel] = HIGH_CONTRAST_CMD;
            break;
    }
}
/****************************************************************************/
void Display_Refresh(void)
{
    uint8_t buffer[14];

    buffer[0] = videoRamOven[0][1];
    buffer[1] = videoRamOven[0][2];
    buffer[2] = videoRamOven[0][3];
    buffer[3] = videoRamOven[0][4];
    buffer[4] = videoRamOven[0][5];
    buffer[5] = 0;
    buffer[6] = videoRamOven_Contranst[0];
    buffer[7] = videoRamOven[1][1];
    buffer[8] = videoRamOven[1][2];
    buffer[9] = videoRamOven[1][3];
    buffer[10] = videoRamOven[1][4];
    buffer[11] = videoRamOven[1][5];
    buffer[12] = 0;
    buffer[13] = videoRamOven_Contranst[1];
    i2cTouchKey_Write(0xA8, buffer);
    //-----------------------------
    buffer[0] = videoRamOven[2][1];
    buffer[1] = videoRamOven[2][2];
    buffer[2] = videoRamOven[2][3];
    buffer[3] = videoRamOven[2][4];
    buffer[4] = videoRamOven[2][5];
    buffer[5] = 0;
    buffer[6] = videoRamOven_Contranst[2];
    buffer[7] = videoRamOven[4][1];
    buffer[8] = videoRamOven[4][2];
    buffer[9] = videoRamOven[4][3];
    buffer[10] = videoRamOven[4][4];
    buffer[11] = videoRamOven[4][5];
    buffer[12] = 0;
    buffer[13] = videoRamOven_Contranst[4];
    i2cTouchKey_Write(0xB8, buffer);
    //------------------------------
    buffer[0] = 0;
    buffer[1] = 0;
    buffer[2] = 0;
    buffer[3] = 0;
    buffer[4] = 0;
    buffer[5] = 0;
    buffer[6] = 0;
    buffer[7] = videoRamOven[3][1];
    buffer[8] = videoRamOven[3][2];
    buffer[9] = videoRamOven[3][3];
    buffer[10] = videoRamOven[3][4];
    buffer[11] = videoRamOven[3][5];
    buffer[12] = 0;
    buffer[13] = videoRamOven_Contranst[3];
    i2cTouchKey_Write(0xC8, buffer);
}
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/