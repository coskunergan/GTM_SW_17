/*
 *  Uart Headers
 *
 *  Created on: Apr 25, 2020
 *
 *  Author: Coskun ERGAN
 */

#ifndef __UART_H
#define __UART_H

#include "USER_PROGRAM.H"

#define TX_BUFFER_SIZE  10
#define RX_BUFFER_SIZE  17

typedef union
{
    uint8_t Value;
    struct
    {
        unsigned Rx_Done: 1;
        unsigned Tx_Done: 1;
    };
} UartEvent_t;

inline void Uart_Ms_Tick(void);
void Uart_Init(void);
bool tx_pop(uint8_t *b);
void rx_push(uint8_t b);
void Uart_Send_Buffer(uint8_t *ptr, uint8_t size);
uint8_t Uart_Get_Buffer(uint8_t *ptr);
void Procces_Uart_Received(void);
inline void Procces_Uart(void);

#endif