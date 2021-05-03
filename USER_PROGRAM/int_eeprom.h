/*
 *  InternalEeprom Header
 *
 *  Created on: Apr 30, 2021
 *
 *  Author: Coskun ERGAN
 */

#ifndef __INT_EEPROM_H
#define __INT_EEPROM_H

#include "USER_PROGRAM.H"

void Int_Eeprom_Write(uint8_t data);
uint8_t Int_Eeprom_Read(void);

#endif 