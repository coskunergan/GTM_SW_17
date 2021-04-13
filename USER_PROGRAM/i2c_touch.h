/*
 *  I2C TOUCH Control Header
 *
 *  Created on: Jan 5, 2021
 *
 *  Author: Coskun ERGAN
 */

#ifndef __I2C_TOUCH_H
#define __I2C_TOUCH_H

#include "USER_PROGRAM.H"

#define TOUCH_BACKLIGHT_ON  0xAA
#define TOUCH_BACKLIGHT_OFF  0x55

void i2cTouchKey_Write(uint8_t write_byte);
bool i2cTouchKey_Read(uint16_t *left_val, uint16_t *rigth_val);

#endif