/*
 *  Uart Library
 *
 *  Created on: Sep 10, 2020
 *
 *  Author: Coskun ERGAN
 */

#include "uart.h"

UartEvent_t UartEvent;

static uint8_t txBuffer[TX_BUFFER_SIZE];
static uint8_t txstart = 0;
static uint8_t txend = 0;

static uint8_t rxBuffer[RX_BUFFER_SIZE];
static uint8_t rxstart = 0;
static uint8_t rxend = 0;

static volatile uint8_t Rx_Timeout_MS=0;
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
#ifdef _BS66F360_
DEFINE_ISR( UART_TXD_RXD, 0x10)
#endif
#ifdef _BS86D20A_
DEFINE_ISR( UART_TXD_RXD, 0x2C)
#endif
{
	uint8_t b;

    if(_txif)
    {       
    	_txif=0; 	    	

		if ( tx_pop(&b) == TRUE ) 
		{
		   _txr_rxr = b;		   		   
		} 
		else 
		{
		   /* Buffer is empty. Turn off TXBL */		   
		   _rxen=1;
		}				
    }

    if(_rxif)
    {           	
    	_rxif=0;
    	Rx_Timeout_MS=7; // 7ms ~3.5 bytes to 4800 baudrate
        rx_push(_txr_rxr);           
    }
}
/****************************************************************************/
void Uart_Ms_Tick(void)
{
	if(Rx_Timeout_MS)
	{		
		Rx_Timeout_MS--;
		if(Rx_Timeout_MS == 0)
		{
			UartEvent.Rx_Done=SET;
		}	
	}	
}
/****************************************************************************/
void Uart_Init(void)
{
     _ucr1= 0x80;
     _ucr2= 0xE5;
     _brg = 206; // 4800 baudrate    
#ifdef _BS86D20A_
     _uarte=1;	
#endif
#ifdef _BS66F360_	
	 _pbs04=1;//TX PB2
     _pbs05=0;//TX
     _pbs06=1;//RX PB3
     _pbs07=0;//RX
     _ure=1;
     _urf=1;     
#endif
}
/****************************************************************************/
bool tx_pop(uint8_t *b)
{				
  	if ( txend - txstart == 0 ) 
  	{
  		UartEvent.Tx_Done=SET;
    	return FALSE;
  	}
  
  	*b = txBuffer[txstart];
  
  	if ( ++txstart >= TX_BUFFER_SIZE ) 
 	{
    	txstart = 0;
  	}  
  	return TRUE;
}
/****************************************************************************/
void tx_push(uint8_t b)
{
  	if ( (txend - txstart) % TX_BUFFER_SIZE == (TX_BUFFER_SIZE - 1) ) 
  	{
  		/* Avoid overflow */
    	return;
  	}  
  	txBuffer[txend] = b;
  	if ( ++txend >= TX_BUFFER_SIZE ) 
  	{
    	txend = 0;
  	}
}
/****************************************************************************/
bool rx_pop(uint8_t *b)
{				
  	if ( rxend - rxstart == 0 ) 
  	{
    	return FALSE;
  	}
  
  	*b = rxBuffer[rxstart];
  
  	if ( ++rxstart >= RX_BUFFER_SIZE ) 
 	{
    	rxstart = 0;
  	}  
  	return TRUE;
}
/****************************************************************************/
void rx_push(uint8_t b)
{
  	if ( (rxend - rxstart) % RX_BUFFER_SIZE == (RX_BUFFER_SIZE - 1) ) 
  	{
  		/* Avoid overflow */
    	return;
  	}  
  	rxBuffer[rxend] = b;
  	if ( ++rxend >= RX_BUFFER_SIZE ) 
  	{
    	rxend = 0;
  	}
}
/****************************************************************************/
void Uart_Send_Buffer(uint8_t *ptr, uint8_t size)
{	
	if(size == 0)
    {
    	return;	
    }
    //disableinterrupt();	
    if(_tidle)
    {
		_rxen=0;    	
   	 	_txr_rxr=*ptr++;	
   	 	size--;
    }
	while(size--)
	{
		tx_push(*ptr++);		
    }
	//enableinterrupt();	
}
/****************************************************************************/
uint8_t Uart_Get_Buffer(uint8_t *ptr)
{	
	uint8_t size=0;
	while(rx_pop(ptr))
	{
		ptr++;	
		size++;
	}
	return size;
}
/****************************************************************************/
void Procces_Uart(void)
{
	if(UartEvent.Rx_Done)
	{
		UartEvent.Rx_Done=RESET;
		Procces_Uart_Received();	
	}
}
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
