/*
 *  I2C TOUCH Control Library
 *
 *  Created on: Jan 5, 2021
 *
 *  Author: Coskun ERGAN
 */

#include "i2c_touch.h"

#define     SDA               _pb0
#define     SCL               _pb1
#define     SDA_INPUT()       _pbc0=1;_pbpu0=1
#define     SDA_OUTPUT()      _pbc0=0

#define     COMMON_SDA           SDA
#define     COMMON_SCL           SCL
#define     COMMON_SDA_INPUT()   SDA_INPUT();
#define     COMMON_SDA_OUTPUT()  SDA_OUTPUT();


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
void i2cTouchKey_Write(uint8_t addr, uint8_t *buffer)
{
    uint8_t bitnum, i, temp;

    addr &= 0xFE; // write bit active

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
    for(i = 0; i < 14; i++)
    {
        temp = *buffer++;
        for(bitnum = 0; bitnum < 8; bitnum++)
        {
            if(temp & 0x80)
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
            temp <<= 1;
            COMMON_SCL = 0;
        }
        DelayI2C();
        COMMON_SCL = 1;
        DelayI2C();
        COMMON_SCL = 0;
        DelayI2C();
    }  
    DelayI2C();
    COMMON_SDA_INPUT();
}
/****************************************************************************/
bool i2cTouchKey_Read(uint8_t addr, uint16_t *val)
{
    uint8_t  bitnum, tempL;

    addr |= 0x1; // read bit set

    tempL = 0;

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
    if(SDA)
    {
        return FALSE;
    }
    DelayI2C();
    COMMON_SCL = 0;
    DelayI2C();

    for(bitnum = 0; bitnum < 8; bitnum++)
    {
        COMMON_SCL = 1;
        tempL <<= 1;
        if(!SDA)
        {
            tempL |= 1;
        }
        COMMON_SCL = 0;
    }
    *val = (uint16_t)tempL;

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
        COMMON_SCL = 1;
        tempL <<= 1;
        if(!SDA)
        {
            tempL |= 1;
        }
        COMMON_SCL = 0;
    }
    *val |= ((uint16_t)tempL << 8);
    DelayI2C();
    return TRUE;
}
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
