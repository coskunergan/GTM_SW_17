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
uint8_t Temp_videoRamOven[4][6];
uint8_t Temp_Cmd[4][2];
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
void All_Display_SpecVal(void)
{
    uint8_t byte, bits, i = 0, bit_odd_even[4] = {0};

    for(byte = 0; byte < 4; byte++)
    {
        for(bits = 0; bits < 11; bits++)
        {
            switch(bits)
            {
                //----------------------------------------------
                case 0:
                {
                    i = 0x01;
                    bit_odd_even[0] = 0;
                    bit_odd_even[1] = 0;
                    bit_odd_even[2] = 0;
                    bit_odd_even[3] = 0;
                    DISPLAY_A_PIN = 0;
                    Delay_Xus(START_BIT_DELAY_OFFSET);
                    DISPLAY_B_PIN = 0;
                    Delay_Xus(START_BIT_DELAY_OFFSET);
                    DISPLAY_C_PIN = 0;
                    Delay_Xus(START_BIT_DELAY_OFFSET);
                    DISPLAY_D_PIN = 0;
                    Delay_Xus(START_BIT_DELAY_OFFSET);
                    Delay_Xus(BIT_DELAY_TIME);
                }
                break;
                //----------------------------------------------
                case 8:
                case 7:
                case 6:
                case 5:
                case 4:
                case 3:
                case 2:
                    i = (i << 1);
                case 1:
                {

                    if(Temp_videoRamOven[0][byte]&i)
                    {
                        DISPLAY_A_PIN = 1;
                        bit_odd_even[0]++;
                    }
                    else
                    {
                        DISPLAY_A_PIN = 0;
                    }
                    if(Temp_videoRamOven[1][byte]&i)
                    {
                        DISPLAY_B_PIN = 1;
                        bit_odd_even[1]++;
                    }
                    else
                    {
                        DISPLAY_B_PIN = 0;
                    }
                    if(Temp_videoRamOven[2][byte]&i)
                    {
                        DISPLAY_C_PIN = 1;
                        bit_odd_even[2]++;
                    }
                    else
                    {
                        DISPLAY_C_PIN = 0;
                    }
                    if(Temp_videoRamOven[3][byte]&i)
                    {
                        DISPLAY_D_PIN = 1;
                        bit_odd_even[3]++;
                    }
                    else
                    {
                        DISPLAY_D_PIN = 0;
                    }
                    Delay_Xus(BIT_DELAY_TIME);
                }
                break;
                //----------------------------------------------
                case 9:
                {
                    if(bit_odd_even[0] % 2)
                    {
                        DISPLAY_A_PIN = 0;
                    }
                    else                        //???'1'
                    {
                        DISPLAY_A_PIN = 1;
                    }
                    Delay_Xus(PARITY_BIT_DELAY_OFFSET);
                    if(bit_odd_even[1] % 2)
                    {
                        DISPLAY_B_PIN = 0;
                    }
                    else                        //???'1'
                    {
                        DISPLAY_B_PIN = 1;
                    }
                    Delay_Xus(PARITY_BIT_DELAY_OFFSET);
                    if(bit_odd_even[2] % 2)
                    {
                        DISPLAY_C_PIN = 0;
                    }
                    else                        //???'1'
                    {
                        DISPLAY_C_PIN = 1;
                    }
                    Delay_Xus(PARITY_BIT_DELAY_OFFSET);
                    if(bit_odd_even[3] % 2)
                    {
                        DISPLAY_D_PIN = 0;
                    }
                    else                        //???'1'
                    {
                        DISPLAY_D_PIN = 1;
                    }
                    Delay_Xus(PARITY_BIT_DELAY_OFFSET);
                    Delay_Xus(BIT_DELAY_TIME);
                }
                break;
                //----------------------------------------------
                case 10:
                {
                    DISPLAY_A_PIN = 1;
                    Delay_Xus(STOP_BIT_DELAY_OFFSET);
                    DISPLAY_B_PIN = 1;
                    Delay_Xus(STOP_BIT_DELAY_OFFSET);
                    DISPLAY_C_PIN = 1;
                    Delay_Xus(STOP_BIT_DELAY_OFFSET);
                    DISPLAY_D_PIN = 1;
                    Delay_Xus(STOP_BIT_DELAY_OFFSET);
                    //Delay_Xus(BIT_DELAY_TIME);
                }
                break;
            }
        }
    }
}
/*************************************************************************/
void Clock_Display_SpecVal(void)
{
    uint8_t byte, bits, i = 0, bit_odd_even = 0;

    for(byte = 4; byte < 6; byte++)
    {
        for(bits = 0; bits < 11; bits++)
        {
            switch(bits)
            {
                //----------------------------------------------
                case 0:
                {
                    i = 0x01;
                    bit_odd_even = 0;
                    DISPLAY_CLOCK_PIN = 0;
                    Delay_Xus(CLOCK_DELAY_TIME);
                }
                break;
                //----------------------------------------------
                case 8:
                case 7:
                case 6:
                case 5:
                case 4:
                case 3:
                case 2:
                    i = (i << 1);
                case 1:
                {
                    if(Temp_videoRamOven[0][byte]&i)
                    {
                        DISPLAY_CLOCK_PIN = 1;
                        bit_odd_even++;
                    }
                    else
                    {
                        DISPLAY_CLOCK_PIN = 0;
                    }
                    Delay_Xus(CLOCK_DELAY_TIME);
                }
                break;
                //----------------------------------------------
                case 9:
                {
                    if(bit_odd_even % 2)
                    {
                        DISPLAY_CLOCK_PIN = 0;
                    }
                    else                        //???'1'
                    {
                        DISPLAY_CLOCK_PIN = 1;
                    }
                    Delay_Xus(CLOCK_DELAY_TIME);
                }
                break;
                //----------------------------------------------
                case 10:
                {
                    DISPLAY_CLOCK_PIN = 1;
                    Delay_Xus(CLOCK_DELAY_TIME);
                }
                break;
            }
        }
    }
}
/*************************************************************************/
void All_Display_CmdVal(void)
{
    uint8_t byte, bits, i = 0, bit_odd_even[4] = {0};

    for(byte = 0; byte < 2; byte++)
    {
        for(bits = 0; bits < 11; bits++)
        {
            switch(bits)
            {
                //----------------------------------------------
                case 0:
                {
                    i = 0x01;
                    bit_odd_even[0] = 0;
                    bit_odd_even[1] = 0;
                    bit_odd_even[2] = 0;
                    bit_odd_even[3] = 0;
                    DISPLAY_A_PIN = 0;
                    Delay_Xus(START_BIT_DELAY_OFFSET);
                    DISPLAY_B_PIN = 0;
                    Delay_Xus(START_BIT_DELAY_OFFSET);
                    DISPLAY_C_PIN = 0;
                    Delay_Xus(START_BIT_DELAY_OFFSET);
                    DISPLAY_D_PIN = 0;
                    Delay_Xus(START_BIT_DELAY_OFFSET);
                    Delay_Xus(BIT_DELAY_TIME);
                }
                break;

                //----------------------------------------------
                //??????        8?bit(52us),????,LSB
                case 8:
                case 7:
                case 6:
                case 5:
                case 4:
                case 3:
                case 2:
                    i = (i << 1);
                case 1:
                {
                    if(Temp_Cmd[0][byte]&i)
                    {
                        DISPLAY_A_PIN = 1;
                        bit_odd_even[0]++;
                    }
                    else
                    {
                        DISPLAY_A_PIN = 0;
                    }
                    if(Temp_Cmd[1][byte]&i)
                    {
                        DISPLAY_B_PIN = 1;
                        bit_odd_even[1]++;
                    }
                    else
                    {
                        DISPLAY_B_PIN = 0;
                    }
                    if(Temp_Cmd[2][byte]&i)
                    {
                        DISPLAY_C_PIN = 1;
                        bit_odd_even[2]++;
                    }
                    else
                    {
                        DISPLAY_C_PIN = 0;
                    }
                    if(Temp_Cmd[3][byte]&i)
                    {
                        DISPLAY_D_PIN = 1;
                        bit_odd_even[3]++;
                    }
                    else
                    {
                        DISPLAY_D_PIN = 0;
                    }
                    Delay_Xus(BIT_DELAY_TIME);
                }
                break;
                //----------------------------------------------
                case 9:
                {
                    if(bit_odd_even[0] % 2)
                    {
                        DISPLAY_A_PIN = 0;
                    }
                    else                        //???'1'
                    {
                        DISPLAY_A_PIN = 1;
                    }
                    Delay_Xus(PARITY_BIT_DELAY_OFFSET);
                    if(bit_odd_even[1] % 2)
                    {
                        DISPLAY_B_PIN = 0;
                    }
                    else                        //???'1'
                    {
                        DISPLAY_B_PIN = 1;
                    }
                    Delay_Xus(PARITY_BIT_DELAY_OFFSET);
                    if(bit_odd_even[2] % 2)
                    {
                        DISPLAY_C_PIN = 0;
                    }
                    else                        //???'1'
                    {
                        DISPLAY_C_PIN = 1;
                    }
                    Delay_Xus(PARITY_BIT_DELAY_OFFSET);
                    if(bit_odd_even[3] % 2)
                    {
                        DISPLAY_D_PIN = 0;
                    }
                    else                        //???'1'
                    {
                        DISPLAY_D_PIN = 1;
                    }
                    Delay_Xus(PARITY_BIT_DELAY_OFFSET);
                    Delay_Xus(BIT_DELAY_TIME);
                }
                break;
                //----------------------------------------------
                case 10:
                {
                    DISPLAY_A_PIN = 1;
                    Delay_Xus(STOP_BIT_DELAY_OFFSET);
                    DISPLAY_B_PIN = 1;
                    Delay_Xus(STOP_BIT_DELAY_OFFSET);
                    DISPLAY_C_PIN = 1;
                    Delay_Xus(STOP_BIT_DELAY_OFFSET);
                    DISPLAY_D_PIN = 1;
                    Delay_Xus(STOP_BIT_DELAY_OFFSET);
                    Delay_Xus(BIT_DELAY_TIME);
                }
                break;
            }
        }
    }
}
/*************************************************************************/
void Display_Time_Tick(void)
{
    volatile static uint8_t showtime, cmdtime, addto1ms = 0;
    //--------------------------------------
    if(showtime == addto1ms)
    {
        All_Display_SpecVal();
        Clock_Display_SpecVal();
        showtime = addto1ms + 100;
        cmdtime = addto1ms + 50;
    }
    if(cmdtime == addto1ms)
    {
        All_Display_CmdVal();
    }
    //--------------------------------------
    addto1ms++;
}
/*************************************************************************/
void PowerOn_Display_Full(void)
{
    DISPLAY_A_PIN = 1;
    DISPLAY_B_PIN = 1;
    DISPLAY_C_PIN = 1;
    DISPLAY_D_PIN = 1;

    Temp_videoRamOven[0][0] = 0x08;
    Temp_videoRamOven[1][0] = 0x08;
    Temp_videoRamOven[2][0] = 0x08;
    Temp_videoRamOven[3][0] = 0x08;

    Temp_Cmd[0][0] = 0x18;
    Temp_Cmd[0][1] = HIGH_CONTRAST_CMD;
    Temp_Cmd[1][0] = 0x18;
    Temp_Cmd[1][1] = HIGH_CONTRAST_CMD;
    Temp_Cmd[2][0] = 0x18;
    Temp_Cmd[2][1] = HIGH_CONTRAST_CMD;
    Temp_Cmd[3][0] = 0x18;
    Temp_Cmd[3][1] = HIGH_CONTRAST_CMD;

    Temp_videoRamOven[0][1] = 0xFF;
    Temp_videoRamOven[0][2] = 0xFF;
    Temp_videoRamOven[0][3] = 0xF7;
    Temp_videoRamOven[0][4] = 0xFF;
    Temp_videoRamOven[0][5] = 0xFF;

    Temp_videoRamOven[1][1] = 0xFF;
    Temp_videoRamOven[1][2] = 0xFF;
    Temp_videoRamOven[1][3] = 0xF7;

    Temp_videoRamOven[2][1] = 0xFF;
    Temp_videoRamOven[2][2] = 0xFF;
    Temp_videoRamOven[2][3] = 0xF7;

    Temp_videoRamOven[3][1] = 0xFF;
    Temp_videoRamOven[3][2] = 0xFF;
    Temp_videoRamOven[3][3] = 0xF7;

    DelayMs(50);
    All_Display_SpecVal();
    Clock_Display_SpecVal();
    DelayMs(30);
    All_Display_CmdVal();
}
/*************************************************************************/
void Display_DotPointWrite(Display_t sel, bool dot_point)
{
    if(sel == DISPLAY_TIME_LOW)
    {
        Temp_videoRamOven[0][5] &= ~dbit(seg_db);
        if(dot_point)
        {
            Temp_videoRamOven[0][5] |= dbit(seg_db);
        }
    }
    else if(sel == DISPLAY_TIME_HIGH)
    {
        Temp_videoRamOven[0][4] &= ~dbit(seg_db);
        if(dot_point)
        {
            Temp_videoRamOven[0][4] |= dbit(seg_db);
        }
    }
    else
    {
        Temp_videoRamOven[sel][1] &= ~dbit(seg_db);
        if(dot_point)
        {
            Temp_videoRamOven[sel][1] |= dbit(seg_db);
        }
    }
}
/****************************************************************************/
void Display_CharacterWrite(Display_t sel, Character_t value)
{
    if(sel == DISPLAY_TIME_LOW)
    {
        Temp_videoRamOven[0][5] = Display_Char_Table[value];
    }
    else if(sel == DISPLAY_TIME_HIGH)
    {
        Temp_videoRamOven[0][4] = Display_Char_Table[value];
    }
    else
    {
        Temp_videoRamOven[sel][1] = Display_Char_Table[value];
    }
}
/****************************************************************************/
void Display_BarWrite(Display_t sel, uint8_t value)
{
    Temp_videoRamOven[sel][2] &= ~Bar_Display_Table[10][0];
    Temp_videoRamOven[sel][3] &= ~Bar_Display_Table[10][1];
    Temp_videoRamOven[sel][2] |= Bar_Display_Table[value][0];
    Temp_videoRamOven[sel][3] |= Bar_Display_Table[value][1];
}
/****************************************************************************/
void Display_IconWrite(Display_t sel, Icon_t icon, bool value)
{
    switch(icon)
    {
        case  WARM_MIN_ICON:
        case  WARM_MID_ICON:
        case  WARM_MAX_ICON:
            Temp_videoRamOven[sel][2] &= ~Warn_Icon_Table[icon];
            if(value)
            {
                Temp_videoRamOven[sel][2] |= Warn_Icon_Table[icon];
            }
            break;
        case  BRIDGE_ICON:
            Temp_videoRamOven[sel][3] &= ~0x10;
            if(value)
            {
                Temp_videoRamOven[sel][3] |= 0x10;
            }
            break;
        case  TIMER_ICON:
            Temp_videoRamOven[sel][3] &= ~0x20;
            if(value)
            {
                Temp_videoRamOven[sel][3] |= 0x20;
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
            Temp_Cmd[sel][1] = 0;
            break;
        case 1:
            Temp_Cmd[sel][1] = LOW_CONTRAST_CMD;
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
            Temp_Cmd[sel][1] = HIGH_CONTRAST_CMD;
            break;
    }
}
/****************************************************************************/
void Display_Refresh(void)
{
    uint8_t buffer[14];

    i2cTouchKey_Write(0xA8, buffer);
    //-----------------------------
    i2cTouchKey_Write(0xB8, buffer);
    //------------------------------
    buffer[0] = Temp_videoRamOven[0][1];
    buffer[1] = Temp_videoRamOven[0][2];
    buffer[2] = Temp_videoRamOven[0][3];
    buffer[3] = Temp_videoRamOven[0][4];
    buffer[4] = Temp_videoRamOven[0][5];
    buffer[5] = 0;
    buffer[6] = 0xBA;
    buffer[7] = Temp_videoRamOven[1][1];
    buffer[8] = Temp_videoRamOven[1][2];
    buffer[9] = Temp_videoRamOven[1][3];
    buffer[10] = Temp_videoRamOven[1][4];
    buffer[11] = Temp_videoRamOven[1][5];
    buffer[12] = 0;
    buffer[13] = 0xBA;
    i2cTouchKey_Write(0xC8, buffer);
}
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/