/*
 *  I2C TOUCH Control Library
 *
 *  Created on: Jan 5, 2021
 *
 *  Author: Coskun ERGAN
 */

#include "i2c_touch.h"

#define     SDA_L               _pb0
#define     SCL_L               _pb1
#define     SDA_L_INPUT()       _pbc0=1;_pbpu0=1
#define     SDA_L_OUTPUT()      _pbc0=0

#define     SDA_R               _pf5
#define     SCL_R               _pf3
#define     SDA_R_INPUT()       _pfc5=1;_pfpu5=1
#define     SDA_R_OUTPUT()      _pfc5=0

#define     COMMON_SDA           SDA_R=SDA_L
#define     COMMON_SCL           SCL_R=SCL_L
#define     COMMON_SDA_INPUT()   SDA_R_INPUT();SDA_L_INPUT();
#define     COMMON_SDA_OUTPUT()  SDA_R_OUTPUT();SDA_L_OUTPUT();

#define     CON_ADDR    0x81

/****************************************************************************/
void DelayI2C(void)
{
    volatile uint8_t t;
    for(t = 0; t < 4; t++) // ~10uSn
    {
        _nop();
    }
}
/****************************************************************************/
void i2cTouchKey_Write(unsigned char write_byte)
{
    uint8_t    addr = CON_ADDR & 0xFE;
    uint8_t    bitnum;

    COMMON_SDA_OUTPUT();
    COMMON_SCL = 0;
    COMMON_SDA = 1;
    DelayI2C();
    COMMON_SCL = 1;
    DelayI2C();
    COMMON_SDA = 0;
    DelayI2C();
    COMMON_SCL = 0;
    for(bitnum = 0; bitnum < 8; bitnum++)
    {
        if(addr & 0x80)
        {
            COMMON_SDA = 1;
        }
        else
        {
            COMMON_SDA = 0;
        }
        DelayI2C();
        COMMON_SCL = 1;
        addr <<= 1;
        DelayI2C();
        COMMON_SCL = 0;
    }
    DelayI2C();
    COMMON_SCL = 1;
    DelayI2C();
    COMMON_SCL = 0;
    for(bitnum = 0; bitnum < 8; bitnum++)
    {
        if(write_byte & 0x80)
        {
            COMMON_SDA = 1;
        }
        else
        {
            COMMON_SDA = 0;
        }
        DelayI2C();
        COMMON_SCL = 1;
        DelayI2C();
        write_byte <<= 1;
        COMMON_SCL = 0;
    }
    DelayI2C();
    COMMON_SCL = 1;
    DelayI2C();
    COMMON_SCL = 0;
    DelayI2C();
    COMMON_SDA_INPUT();
}
/****************************************************************************/
bool i2cTouchKey_Read(uint16_t *left_val, uint16_t *right_val)
{
    uint8_t  addr = CON_ADDR;
    uint8_t  bitnum, tempR, tempL;

    tempR = tempL = 0;
    COMMON_SDA_OUTPUT();
    COMMON_SCL = 0;
    DelayI2C();
    COMMON_SDA = 1;
    DelayI2C();
    COMMON_SCL = 1;
    DelayI2C();
    COMMON_SDA = 0;
    DelayI2C();
    COMMON_SCL = 0;

    for(bitnum = 0; bitnum < 8; bitnum++)
    {
        if(addr & 0x80)
        {
            COMMON_SDA = 1;
        }
        else
        {
            COMMON_SDA = 0;
        }
        DelayI2C();
        COMMON_SCL = 1;
        addr <<= 1;
        DelayI2C();
        COMMON_SCL = 0;
    }

    DelayI2C();
    COMMON_SDA_INPUT();
    COMMON_SCL = 1;
    DelayI2C();
    if(SDA_R || SDA_L)
    {
        return FALSE;
    }
    DelayI2C();
    COMMON_SCL = 0;
    DelayI2C();

    for(bitnum = 0; bitnum < 8; bitnum++)
    {
        tempR <<= 1;
        COMMON_SCL = 1;
        tempL <<= 1;
        if(!SDA_R)
        {
            tempR |= 1;
        }
        if(!SDA_L)
        {
            tempL |= 1;
        }
        COMMON_SCL = 0;
    }
    *left_val = (uint16_t)tempL;
    *right_val = (uint16_t)tempR;

    COMMON_SDA_OUTPUT();
    COMMON_SDA = 0;
    DelayI2C();
    COMMON_SCL = 1;
    DelayI2C();
    COMMON_SCL = 0;
    DelayI2C();
    COMMON_SDA_INPUT();
    DelayI2C();

    for(bitnum = 0; bitnum < 8; bitnum++)
    {
        tempR <<= 1;
        COMMON_SCL = 1;
        tempL <<= 1;
        if(!SDA_R)
        {
            tempR |= 1;
        }
        if(!SDA_L)
        {
            tempL |= 1;
        }
        COMMON_SCL = 0;
    }
    *left_val |= ((uint16_t)tempL << 8);
    *right_val |= ((uint16_t)tempR << 8);
    
    return TRUE;
}
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
