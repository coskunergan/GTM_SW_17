
#ifndef _TYPEDEF_H
#define _TYPEDEF_H

#include "USER_PROGRAM.H"

typedef union
{
    uint8_t Value;
    struct
    {
        unsigned First_Pressed	: 1;
        unsigned Display_Flip 	: 1;
        unsigned Select_Timer_Display : 1;
        unsigned System_Locked 	: 1;
        unsigned Show_Version  	: 1;
        unsigned Inflow_Setable : 1;
        unsigned System_Pause   : 1;
    };
} Global_Flag_t;

typedef enum
{
    SYSTEM_OFF = 0,
    SYSTEM_ON,
    SYSTEM_LOCK
} System_t;

typedef union
{
    uint8_t Value;
    struct
    {
        unsigned AB	: 1;
        unsigned CD : 1;
        unsigned EF : 1;
    };
} Bridge_Flag_t;

typedef enum
{
    NO_ERROR =			0x00,
    OVERHEAT =			0x01,
    EX_OVERHEAT =		0x02,
    NO_CONNECTION_NTC =	0x04,
    NO_CONNECTION_ZONE =	0x08,
    IGBT_OVERHEAT =		0x10,
    LOW_VOLTAGE =		0x20,
    HIGH_VOLTAGE =		0x40,
    F2_ERROR =			0x80
} Zone_Error_t;

typedef enum
{
    ZONE1 = 0,
    ZONE2,
    ZONE3,
    ZONE4,
    ZONE5,    
    ZONE_NONE,
    NUMBER_OF_ZONE = ZONE_NONE
} Zone_t;

typedef enum
{
    UART1 = 0,
    UART2,
    UART3,
    UART_NONE,
    NUMBER_OF_UART = UART_NONE
} Uart_t;

typedef enum
{
    STEP_0 = 0,
    STEP_1,
    STEP_2,
    STEP_3,
    STEP_4,
    STEP_5,
    STEP_6,
    STEP_7,
    STEP_8,
    STEP_9,
    STEP_B
} Zone_Step_t;

typedef enum
{
    NO_WARM = 0,
    WARM_1,
    WARM_2,
    WARM_3,
    NUMBER_OF_WARM
} Warm_t;

typedef enum
{
    RESET = 0,
    SET = !RESET
} FlagStatus_t;


#endif
