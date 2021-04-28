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
#define     SDA_INPUT()       {_pbc0=1;_pbpu0=1;}
#define     SDA_OUTPUT()      {_pbc0=0;}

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
void i2cSendByte(uint8_t byte)
{
    uint8_t i = 0x80;

    while(i)
    {
        COMMON_SCL = 0;
        if(byte & i)
        {
            COMMON_SDA = 1;
        }
        else
        {
            COMMON_SDA = 0;
        }
        DelayI2C();
        COMMON_SCL = 1;
        i >>= 1;
        DelayI2C();
    }
    COMMON_SCL = 0;
}
/****************************************************************************/
uint8_t i2cGetByte(void)
{
    uint8_t byte = 0, i = 0x80;

    COMMON_SDA_INPUT();

    while(i)
    {
        COMMON_SCL = 0;
        DelayI2C();
        COMMON_SCL = 1;
        DelayI2C();
        if(SDA == 0)
        {
            byte |= i;
        }
        i >>= 1;
    }
    COMMON_SCL = 0;
    COMMON_SDA_OUTPUT();
    return byte;
}
/****************************************************************************/
void i2cTouchKey_Write(uint8_t addr, uint8_t *buffer)
{
    uint8_t i;

    COMMON_SDA_OUTPUT();
    COMMON_SCL = 1;
    DelayI2C();
    COMMON_SDA = 0;
    DelayI2C();
    COMMON_SCL = 0;

    i2cSendByte(addr & 0xFE);

    // ACK Bit
    COMMON_SDA = 0;
    DelayI2C();
    COMMON_SCL = 1;
    DelayI2C();
    COMMON_SCL = 0;
    DelayI2C();

    for(i = 0; i < 13; i++)
    {
        i2cSendByte(*buffer++);
        COMMON_SDA = 0;
        DelayI2C();
        COMMON_SCL = 1;
        DelayI2C();
        COMMON_SCL = 0;
        DelayI2C();
    }

    i2cSendByte(*buffer++);

    // Send NACK + Stop Bits
    COMMON_SDA = 1;
    DelayI2C();
    COMMON_SCL = 1;
    DelayI2C();
    COMMON_SCL = 0;
    DelayI2C();
    COMMON_SDA = 0;
    DelayI2C();
    COMMON_SCL = 1;
    DelayI2C();
    COMMON_SDA = 1;

    DelayI2C();
    COMMON_SCL = 0;

    DelayI2C();
    DelayI2C();
    DelayI2C(); 
}
/****************************************************************************/
bool i2cTouchKey_Read(uint8_t addr, uint32_t *val)
{
    // Send Start Bit
    COMMON_SDA_OUTPUT();
    COMMON_SCL = 1;
    DelayI2C();
    COMMON_SDA = 0;
    DelayI2C();
    COMMON_SCL = 0;

    i2cSendByte(addr | 0x01);

    // Read ACK Bit
    COMMON_SDA_INPUT();
    DelayI2C();
    COMMON_SCL = 1;
    DelayI2C();
    if(SDA)
    {
        DelayI2C();
        DelayI2C();
        DelayI2C();
        return FALSE;
    }
    DelayI2C();
    COMMON_SCL = 0;
    DelayI2C();

    *val =  i2cGetByte();

    // ACK Bit
    COMMON_SDA = 0;
    DelayI2C();
    COMMON_SCL = 1;
    DelayI2C();
    COMMON_SCL = 0;
    DelayI2C();

    *val |= ((uint32_t)i2cGetByte() << 8);

    // ACK Bit
    COMMON_SDA = 0;
    DelayI2C();
    COMMON_SCL = 1;
    DelayI2C();
    COMMON_SCL = 0;
    DelayI2C();

    *val |= ((uint32_t)i2cGetByte() << 16);

    // Send NACK + Stop Bits
    COMMON_SDA = 1;
    DelayI2C();
    COMMON_SCL = 1;
    DelayI2C();
    COMMON_SCL = 0;
    DelayI2C();
    COMMON_SDA = 0;
    DelayI2C();
    COMMON_SCL = 1;
    DelayI2C();
    COMMON_SDA = 1;

    DelayI2C();
    COMMON_SCL = 0;

    DelayI2C();
    DelayI2C();
    DelayI2C();

    return TRUE;
}
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
