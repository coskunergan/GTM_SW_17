/*
 *  Oven/Zone Management Control Library
 *
 *  Created on: Dec 6, 2020
 *
 *  Author: Coskun ERGAN
 */

#include "management.h"

//-------------------------------
uint8_t Key_Value;
uint8_t Slider_Value;
System_t System;
Global_Flag_t Flag;
Zone_t Select_Zone;
Uart_t Select_Uart;
Zone_Step_t Zone_Step[NUMBER_OF_ZONE];
Zone_Error_t Zone_Errors[NUMBER_OF_ZONE];
FlagStatus_t Zone_NoPan_Flag[NUMBER_OF_ZONE];
//-------------------------------
Character_t Display_Show_Char[NUMBEROFDISPLAY][2];
FlagStatus_t Display_Show_Point[NUMBEROFDISPLAY][2];
FlagStatus_t Display_Timer_Icon_Point[NUMBER_OF_ZONE][2];
//-------------------------------
const uint16_t Power_Table_Region[NUMBER_OF_REGION] = {POWER_TABLE_REGION};
const uint8_t Power_Table_Bridge[13] = {POWER_TABLE_BRIDGE};
const uint8_t Power_Table_Zone[NUMBER_OF_ZONE][13] =
{
    {POWER_TABLE_ZONE1},
    {POWER_TABLE_ZONE2},
    {POWER_TABLE_ZONE3},
    {POWER_TABLE_ZONE4},
    {POWER_TABLE_ZONE5}
};
//-------------------------------
uint8_t Receive_Buffer[24];
//-------------------------------
uint8_t Version_Show_State;
uint8_t Timer_Set_Value;
uint8_t Alarm_Repeat_Counter;
//-------------------------------
uint16_t Total_Power;
uint16_t Total_Power_Limit;
uint16_t Region_Power[NUMBER_OF_REGION];
//-------------------------------
uint8_t Zone_Real_Step[NUMBER_OF_ZONE];
uint8_t Zone_Set_Step[NUMBER_OF_ZONE];
uint8_t Zone_Reduction[NUMBER_OF_ZONE];
uint8_t Zone_Dedect_State[NUMBER_OF_ZONE];
uint8_t Opening_Concerto[NUMBER_OF_ZONE];
uint8_t BarDisplaySeep_Timer[NUMBER_OF_ZONE];
//-------------------------------
Bridge_Flag_t BridgeFlag;
uint8_t Bridge_Activate_State[NUMBER_OF_BRIDGE];
//-------------------------------
uint8_t Safety_Off_Count;
//-------------------------------
uint8_t OvenTemperature[NUMBER_OF_ZONE];
Warm_t OvenKeepWarm[NUMBER_OF_ZONE];
#ifdef  POWER_SELECTION_ACTIVE
uint8_t PowerMenuOn;
uint8_t PowerSel;
const uint8_t PowerLimitTable[] = { 28, 29, 35, 36, 60, 64, 65, 70, 71, 72, 90, 95, 99,(DEFAULT_POWER_LIMIT / 100) };
#endif
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
void System_Initalize(void) // 6 zone ok
{
    Fan_t fan;

    Relay_Zero();

    DelayMs(100);

    for(fan = 0; fan < FAN_COUNT; fan++)
    {
        FanSpeed_Control(FAN_MAX, fan);
    }

#ifndef TEST_MODE
    Buzzer_Beep(START_BEEP_MS);
#endif

    PowerOn_Display_Full();

    Stop_All_Timers();

    Total_Power_Limit = DEFAULT_POWER_LIMIT;

#ifdef  POWER_SELECTION_ACTIVE
    for(PowerSel = 0; PowerSel < sizeof(PowerLimitTable) - 1; PowerSel++)
    {
        if(PowerLimitTable[PowerSel] == Int_Eeprom_Read())
        {
            Total_Power_Limit = (Int_Eeprom_Read() * 100);
            break;
        }
    }
#endif

    Start_Timer(ZONE_STATE_PROCCES_TIMER, ZONE_STATE_PROCCES_TIMEOUT + FULL_SEGMENT_TEST_DELAY);
    Start_Timer(UART_PROCCES_TIMER, UART_PROCCES_TIMEOUT);
    Start_Timer(DISPLAY_FLIP_TIMER, DISPLAY_FLIP_TIMEOUT);
    Start_Timer(SECOND_PROCCES_TIMER, SECOND_PROCCES_TIMEOUT);
    Start_Timer(POWER_LIMIT_PROCCES_TIMER, POWER_LIMIT_PROCCES_TIMEOUT);
    Start_Timer(TIME_DISPLAY_PROCCES_TIMER, _SEC(1.1));
#ifdef IRDA_CONTROL_ACTIVE
    Start_Timer(IRDA_PROCCES_TIMER, IRDA_PROCCES_TIMEOUT);
#endif
    Start_Timer(SYSTEM_SAFETY_TIMER, SYSTEM_SAFETY_TIMEOUT);
    Start_Timer(KEY_SEARCH_TIMER, KEY_SEARCH_TIMEOUT);

    BACKLIGHT_LEDS_OFF();
    POWER_ICON_ON();
    CONTROL_LEDS_OFF();
    System_Shutdown();
}
/****************************************************************************/
void System_Shutdown(void) // 6 zone ok
{
    uint8_t zone;
    System = SYSTEM_OFF;
    Flag.Select_Timer_Display = RESET;
#ifdef BRIDGE_AB_ACTIVE
    BridgeFlag.AB = RESET;
#endif
#ifdef BRIDGE_CD_ACTIVE
    BridgeFlag.CD = RESET;
#endif
#ifdef BRIDGE_EF_ACTIVE
    BridgeFlag.EF = RESET;
#endif
    Select_Zone = ZONE_NONE;
    Stop_Timer(FREE_ALARM_TIMER);
    for(zone = 0; zone < NUMBER_OF_ZONE; zone++)
    {
        Stop_Timer(ZONE1_ALARM_TIMER + zone);
        if(Opening_Concerto[zone] != 10)
        {
            Opening_Concerto[zone] = Zone_Step[zone] + 1;
        }
    }
    Stop_Timer(DISPLAY_CLEAR_TIMER);
    Stop_Timer(KEY_LONG_PRESS_TIMER);
    BACKLIGHT_LEDS_OFF();
}
/****************************************************************************/
void System_Start(void) // 6 zone ok
{
    uint8_t zone;
    Buzzer_Beep(START_BEEP_MS);
    Relay_Pull();
    Select_Zone = ZONE_NONE;
    if(Flag.System_Locked == RESET)
    {
        System = SYSTEM_ON;
    }
    else
    {
        System = SYSTEM_LOCK;
    }
    for(zone = 0; zone < NUMBER_OF_ZONE; zone++)
    {
        BarDisplaySeep_Timer[zone] = BAR_SLEEP_TIMEOUT;
        Zone_Errors[zone] = NO_ERROR;
        Start_Timer(ZONE1_COMMUNICATIN_TIMER + zone, ZONE_COMMUNICATIN_TIMEOUT);
    }
    for(zone = 0; zone < NUMBER_OF_BRIDGE; zone++)
    {
        Bridge_Activate_State[zone] = 0;
    }
    Start_Timer(BRIDGE_ACTIVATE_TIMER, _SEC(10));
    BACKLIGHT_LEDS_ON();
}
/****************************************************************************/
void Decrease_High_Step_Zone(void) //4-5 zone ok
{
    Zone_t zone1, zone2, zone3;

    switch(Select_Zone)
    {
        case ZONE1:
            zone1 = ZONE2;
            zone2 = ZONE3;
            zone3 = ZONE4;
            break;
        case ZONE2:
#ifdef BRIDGE_AB_ACTIVE
            if(BridgeFlag.AB == SET)
            {
                zone1 = ZONE4;
                zone2 = ZONE4;
                zone3 = ZONE3;
            }
            else
#endif
            {
                zone1 = ZONE1;
                zone2 = ZONE3;
                zone3 = ZONE4;
            }
            break;
        case ZONE3:
            zone1 = ZONE1;
            zone2 = ZONE2;
            zone3 = ZONE4;
            break;
        case ZONE4:
        default:
#ifdef BRIDGE_CD_ACTIVE
            if(BridgeFlag.CD == SET)
            {
                zone1 = ZONE2;
                zone2 = ZONE2;
                zone3 = ZONE1;
            }
            else
#endif
            {
                zone1 = ZONE1;
                zone2 = ZONE2;
                zone3 = ZONE3;
            }
            break;
    }
    if((Zone_Step[zone1] >= Zone_Step[zone2]) && (Zone_Step[zone1] >= Zone_Step[zone3]))
    {
        Zone_Step[zone1]--;
    }
    else if((Zone_Step[zone2] >= Zone_Step[zone1]) && (Zone_Step[zone2] >= Zone_Step[zone3]))
    {
        Zone_Step[zone2]--;
    }
    else if((Zone_Step[zone3] >= Zone_Step[zone1]) && (Zone_Step[zone3] >= Zone_Step[zone2]))
    {
        Zone_Step[zone3]--;
    }
}
/****************************************************************************/
void Power_Limit_Procces(void) // 6 zone ok
{
    uint16_t power;
    uint8_t zone;

    Total_Power = 0;
    for(zone = 0; zone < NUMBER_OF_REGION; zone++)
    {
        Region_Power[zone] = 0;
    }
    for(zone = 0; zone < NUMBER_OF_ZONE; zone++)
    {
        power = Zone_Set_Step[zone];
        if(power <= _350W)
        {
            power = (power * 50);
        }
        else if(power == _600W)
        {
            power = 600;
        }
        else if(power == _800W)
        {
            power = 800;
        }
        else
        {
            power = ((power - 10) * 100) + 1000;
        }
        Total_Power += power;
        Region_Power[zone / 2] += power;
    }
    for(zone = 0; zone < NUMBER_OF_REGION; zone++)
    {
        if((Region_Power[zone] > Power_Table_Region[zone]) && ((BridgeFlag.Value & (1 << zone)) == 0))
        {
            if(Select_Zone == (zone * 2))
            {
                Zone_Step[(zone * 2) + 1]--;
            }
            else
            {
                Zone_Step[(zone * 2)]--;
            }
            return;
        }
    }
    if(Total_Power > Total_Power_Limit)
    {
        Decrease_High_Step_Zone();
    }
}
/****************************************************************************/
void Time_Display_Procces(void) // 6 zone ok
{
    uint16_t temp, delay;
    uint8_t zone, timer;

    if(Is_Timer_Active(DISPLAY_CLEAR_TIMER) == RESET)
    {
        Display_Show_Char[DISPLAY_TIME_HIGH][0] = Display_Show_Char[DISPLAY_TIME_HIGH][1] = _NULL;
        Display_Show_Char[DISPLAY_TIME_LOW][0] = Display_Show_Char[DISPLAY_TIME_LOW][1] = _NULL;
        Display_Show_Point[DISPLAY_TIME_HIGH][0] = Display_Show_Point[DISPLAY_TIME_HIGH][1] = RESET;
        Display_Show_Point[DISPLAY_TIME_LOW][0] = Display_Show_Point[DISPLAY_TIME_LOW][1] = RESET;

        if(Flag.Select_Timer_Display == SET)
        {
            if(Timer_Set_Value)
            {
                Start_Timer(ZONE1_ALARM_TIMER + Select_Zone, _SEC((uint16_t)(Timer_Set_Value) * 60));
                for(zone = 0; zone < (NUMBER_OF_ZONE + 1); zone++) // stop other all timer flip!
                {
                    if(NUMBER_OF_ZONE > zone)
                    {
                        if(Display_Timer_Icon_Point[zone][0] == SET)
                        {
                            Display_Timer_Icon_Point[zone][1] = SET;
                        }
                    }
                    else if(Display_Show_Point[DISPLAY_TIME_LOW][0] == SET)
                    {
                        Display_Show_Point[DISPLAY_TIME_LOW][1] = SET;
                    }
                }
                if(Select_Zone != ZONE_NONE)
                {
                    Display_Timer_Icon_Point[Select_Zone][0] = SET;
                    Display_Timer_Icon_Point[Select_Zone][1] = RESET;
                }
                else
                {
                    Display_Show_Point[DISPLAY_TIME_LOW][0] = SET;
                    Display_Show_Point[DISPLAY_TIME_LOW][1] = RESET;
                }
            }
            else
            {
                Stop_Timer(ZONE1_ALARM_TIMER + Select_Zone);
            }
            Display_Show_Char[DISPLAY_TIME_HIGH][0] = Display_Show_Char[DISPLAY_TIME_HIGH][1] = ((Timer_Set_Value / 10) % 10);
            Display_Show_Char[DISPLAY_TIME_LOW][0] = Display_Show_Char[DISPLAY_TIME_LOW][1] = (Timer_Set_Value % 10);
        }
        else
        {
            delay = 0xFFFF;
            timer = 0xFF;
            for(zone = 0; zone < (NUMBER_OF_ZONE + 1); zone++) // find to small elapsed time.
            {
                if(Is_Timer_Active(ZONE1_ALARM_TIMER + zone) == SET)
                {
                    temp = Get_Timer_Elapsed(ZONE1_ALARM_TIMER + zone);
                    if(NUMBER_OF_ZONE > zone)
                    {
                        Display_Timer_Icon_Point[zone][0] = Display_Timer_Icon_Point[zone][1] = SET;
                    }
                    else
                    {
                        Start_Timer(SYSTEM_OFF_TIMER, SYSTEM_OFF_TIMEOUT); // shift for alarm.
                        Display_Show_Point[DISPLAY_TIME_LOW][0] = Display_Show_Point[DISPLAY_TIME_LOW][1] = SET;
                    }
                    if(temp < delay)
                    {
                        delay = temp;
                        timer = zone;
                    }
                }
                else
                {
                    if(NUMBER_OF_ZONE > zone)
                    {
                        Display_Timer_Icon_Point[zone][0] = Display_Timer_Icon_Point[zone][1] = RESET;
                    }
                    else
                    {
                        Display_Show_Point[DISPLAY_TIME_LOW][0] = Display_Show_Point[DISPLAY_TIME_LOW][1] = RESET;
                    }
                }
            }
            if(timer != 0xFF)
            {
                if(NUMBER_OF_ZONE > timer)
                {
                    Display_Timer_Icon_Point[timer][1] = RESET;
                }
                else
                {
                    Display_Show_Point[DISPLAY_TIME_LOW][1] = RESET;
                }
                delay += 600;
                Display_Show_Char[DISPLAY_TIME_HIGH][0] = Display_Show_Char[DISPLAY_TIME_HIGH][1] = ((delay / 6000) % 10);
                Display_Show_Char[DISPLAY_TIME_LOW][0] = Display_Show_Char[DISPLAY_TIME_LOW][1] = ((delay / 600) % 10);
            }
        }

        if(Alarm_Repeat_Counter)
        {
            Display_Show_Char[DISPLAY_TIME_HIGH][0] = _0;
            Display_Show_Char[DISPLAY_TIME_LOW][0] = _0;
            Display_Show_Char[DISPLAY_TIME_HIGH][1] = _NULL;
            Display_Show_Char[DISPLAY_TIME_LOW][1] = _NULL;
        }
        else if((Key_Value) && (System == SYSTEM_LOCK))
        {
            Start_Timer(DISPLAY_CLEAR_TIMER, KEY_LOCK_DISPLAY_TIMEOUT);
            Display_Show_Char[DISPLAY_TIME_HIGH][0] = Display_Show_Char[DISPLAY_TIME_HIGH][1] = _L;
            Display_Show_Char[DISPLAY_TIME_LOW][0] = Display_Show_Char[DISPLAY_TIME_LOW][1] = _o;
            Display_Show_Point[DISPLAY_TIME_HIGH][0] = Display_Show_Point[DISPLAY_TIME_HIGH][1] = RESET;
            Display_Show_Point[DISPLAY_TIME_LOW][0] = Display_Show_Point[DISPLAY_TIME_LOW][1] = RESET;
        }
        for(zone = 0; zone < NUMBER_OF_ZONE; zone++)
        {
            if(Zone_Errors[zone] & NO_CONNECTION_NTC)
            {
                Display_Show_Char[DISPLAY_TIME_HIGH][0] = Display_Show_Char[DISPLAY_TIME_HIGH][1] = _F;
                Display_Show_Char[DISPLAY_TIME_LOW][0] = Display_Show_Char[DISPLAY_TIME_LOW][1] = _3;
                Display_Show_Point[DISPLAY_TIME_HIGH][0] = Display_Show_Point[DISPLAY_TIME_HIGH][1] = RESET;
                Display_Show_Point[DISPLAY_TIME_LOW][0] = Display_Show_Point[DISPLAY_TIME_LOW][1] = RESET;
            }
        }
        if(Flag.System_Pause == SET)
        {
            Display_Show_Char[DISPLAY_TIME_HIGH][0] = _EQUAL;
            Display_Show_Char[DISPLAY_TIME_LOW][0] = _EQUAL;
            Display_Show_Char[DISPLAY_TIME_HIGH][1] = _EQUAL;
            Display_Show_Char[DISPLAY_TIME_LOW][1] = _EQUAL;
        }
    }
    Display_CharacterWrite(DISPLAY_TIME_HIGH, Display_Show_Char[DISPLAY_TIME_HIGH][Flag.Display_Flip]);
    Display_DotPointWrite(DISPLAY_TIME_HIGH, Display_Show_Point[DISPLAY_TIME_HIGH][Flag.Display_Flip]);
    Display_CharacterWrite(DISPLAY_TIME_LOW, Display_Show_Char[DISPLAY_TIME_LOW][Flag.Display_Flip]);
    Display_DotPointWrite(DISPLAY_TIME_LOW, Display_Show_Point[DISPLAY_TIME_LOW][Flag.Display_Flip]);
}
/****************************************************************************/
void Zone_Procces(Zone_t zone) // 6 zone ok
{
    Character_t char1, char2;
    char1 = _NULL;
    char2 = _NULL;

    if(System == SYSTEM_OFF)
    {
        Zone_Step[zone] = STEP_0;
        OvenKeepWarm[zone] = NO_WARM;
        Display_Show_Point[zone][0] = Display_Show_Point[zone][1] = RESET;
        Stop_Timer(ZONE1_PAN_TIMER + zone);
        Zone_NoPan_Flag[zone] = RESET;
        Display_ContrastWrite(zone, 1);
        if(Zone_Errors[zone] == OVERHEAT)
        {
            char1 = char2 = _H;
            Start_Timer(SYSTEM_OFF_TIMER, SYSTEM_OFF_TIMEOUT);
        }
    }
    else if(Zone_Errors[zone] & (~OVERHEAT))
    {
        Zone_Step[zone] = STEP_0;
        OvenKeepWarm[zone] = NO_WARM;
        char1 = _E;
        switch(Zone_Errors[zone] & (~OVERHEAT))
        {
            case NO_CONNECTION_ZONE:
                char1 = _F;
                char2 = _1;
                break;
            case IGBT_OVERHEAT:
                char2 = _2;
                break;
            case NO_CONNECTION_NTC:
                char2 = _E;
                break;
            case EX_OVERHEAT:
                char2 = _1;
                break;
            case HIGH_VOLTAGE:
                char2 = _3;
                break;
            case LOW_VOLTAGE:
                char2 = _4;
                break;
            case OVERHEAT:
                break;
            case F2_ERROR:
                char1 = _F;
                char2 = _2;
                break;
            default:
                break;
        }
        Display_Show_Point[zone][0] = Display_Show_Point[zone][1] = RESET;
    }
    else if(Flag.System_Pause == SET)
    {
        Display_Show_Point[zone][0] = Display_Show_Point[zone][1] = RESET;
        Stop_Timer(ZONE1_PAN_TIMER + zone);
        Zone_NoPan_Flag[zone] = RESET;
        char1 = char2 = _EQUAL;
        Start_Timer(SYSTEM_OFF_TIMER, SYSTEM_OFF_TIMEOUT);
        Display_ContrastWrite(zone, 1);
    }
    else if(System == SYSTEM_ON || System == SYSTEM_LOCK)
    {
        Display_Show_Point[zone][0] = RESET;
        Display_Show_Point[zone][1] = RESET;
        if(Select_Zone == zone)
        {
            OvenKeepWarm[zone] = NO_WARM;
            BarDisplaySeep_Timer[zone] = 1;
            Display_ContrastWrite(zone, 10);
            if(Flag.Select_Timer_Display == RESET)
            {
                Zone_Step[zone] = Slider_Value;
            }
            if(Zone_Step[zone] == STEP_B)
            {
                char1 = char2 = _P;
            }
            else
            {
                char1 = char2 = Zone_Step[zone];
            }
            Display_Show_Point[zone][0] = SET;
        }
        else if(Zone_Step[zone] > STEP_0)
        {
            BarDisplaySeep_Timer[zone] = BAR_SLEEP_TIMEOUT;
            Display_ContrastWrite(zone, 10);
            Start_Timer(SYSTEM_OFF_TIMER, SYSTEM_OFF_TIMEOUT);
            //------------------
            if(Zone_Step[zone] >= STEP_9)
            {
                if(Is_Timer_Active(ZONE1_POWER_REDUCTION_TIMER + zone) == RESET)
                {
                    Start_Timer(ZONE1_POWER_REDUCTION_TIMER + zone, POWER_REDUCTION_TIMEOUT);
                }
            }
            //------------------
            if(Zone_NoPan_Flag[zone] == SET)
            {
                if(Zone_Errors[zone] == OVERHEAT)
                {
                    char1 = _H;
                }
                else
                {
                    char1 = _U;
                }
                char2 = __;
            }
            else
            {
                if(Zone_Step[zone] == STEP_B)
                {
                    char1 = char2 = _P;
                }
                else if(OvenKeepWarm[zone])
                {
                    char1 = char2 = _WARM;
                }
                else
                {
                    char1 = char2 = Zone_Step[zone];
                }
                if(Is_Timer_Active(ZONE1_PAN_TIMER + zone) == RESET)
                {
                    Start_Timer(ZONE1_PAN_TIMER + zone, PAN_TIMEOUT);
                }
            }
        }
        else
        {
            Display_ContrastWrite(zone, 1);
            Stop_Timer(ZONE1_PAN_TIMER + zone);
            Zone_NoPan_Flag[zone] = RESET;
            if(Zone_Errors[zone] == OVERHEAT)
            {
                char1 = _H;
#ifdef PAN_DEDECT_ACTIVE
                if(Zone_Dedect_State[zone])
                {
                    Display_ContrastWrite(zone, 10);
                    char2 = _0;
                }
                else
#endif
                {
                    char2 = _NULL;
                }
            }
            else
            {
#ifdef PAN_DEDECT_ACTIVE
                if(Zone_Dedect_State[zone] == 1)
                {
                    Display_ContrastWrite(zone, 10);
                    char1 = _0;
                    char2 = _0;
                }
#endif
            }
        }
    }
    //----------------
    if(Zone_Step[zone] < STEP_9)
    {
        Zone_Reduction[zone] = 0;
    }
    Zone_Set_Step[zone] = Power_Table_Zone[zone][(Zone_Step[zone] + Zone_Reduction[zone])];
    //----------------
#ifdef BRIDGE_AB_ACTIVE
    if(BridgeFlag.AB == SET)
    {
        if(zone == ZONE2)
        {
            char1 = char2 = _BRIDGE;
            Zone_Step[ZONE2] = Zone_Step[ZONE1];
            Zone_Set_Step[ZONE2] = Zone_Set_Step[ZONE1];
            OvenKeepWarm[ZONE2] = OvenKeepWarm[ZONE1];
        }
        else if(zone == ZONE1)
        {
            Zone_Set_Step[zone] = Power_Table_Bridge[(Zone_Step[zone] + Zone_Reduction[zone])];
        }
    }
#endif
#ifdef BRIDGE_CD_ACTIVE
    if(BridgeFlag.CD == SET)
    {
        if(zone == ZONE3)
        {
            char1 = char2 = _BRIDGE;
            Zone_Step[ZONE3] = Zone_Step[ZONE4];
            Zone_Set_Step[ZONE3] = Zone_Set_Step[ZONE4];
            OvenKeepWarm[ZONE3] = OvenKeepWarm[ZONE4];
        }
        else if(zone == ZONE4)
        {
            Zone_Set_Step[zone] = Power_Table_Bridge[(Zone_Step[zone] + Zone_Reduction[zone])];
        }
    }
#endif
#ifdef BRIDGE_EF_ACTIVE
    if(Flag.Bridge_EF == SET)
    {
        if(zone == ZONE5)
        {
            char1 = char2 = _BRIDGE;
            Zone_Step[ZONE5] = Zone_Step[ZONE6];
            Zone_Set_Step[ZONE5] = Zone_Set_Step[ZONE6];
        }
        else if(zone == ZONE6)
        {
            Zone_Set_Step[zone] = Power_Table_Bridge[(Zone_Step[zone] + Zone_Reduction[zone])];
        }
    }
#endif

    if(System == SYSTEM_OFF)
    {
        if(Opening_Concerto[zone] > 0)
        {
            Display_BarWrite(zone, --Opening_Concerto[zone]);
            if(Opening_Concerto[zone] < 9)
            {
                Display_IconWrite(zone, WARM_MAX_ICON, RESET);
            }
            if(Opening_Concerto[zone] < 6)
            {
                Display_IconWrite(zone, WARM_MID_ICON, RESET);
            }
            if(Opening_Concerto[zone] < 3)
            {
                Display_IconWrite(zone, WARM_MIN_ICON, RESET);
            }
        }
    }
    else
    {
        if(Zone_Step[zone] > 0 && Opening_Concerto[zone] != 11)
        {
            Opening_Concerto[zone] = 11;
            Display_IconWrite(zone, WARM_MIN_ICON, SET);
            Display_IconWrite(zone, WARM_MID_ICON, SET);
            Display_IconWrite(zone, WARM_MAX_ICON, SET);
        }
        if(Opening_Concerto[zone] < 10)
        {
            Display_BarWrite(zone, ++Opening_Concerto[zone]);
            switch(Opening_Concerto[zone])
            {
                case 3:
                    Display_IconWrite(zone, WARM_MIN_ICON, SET);
                    break;
                case 6:
                    Display_IconWrite(zone, WARM_MID_ICON, SET);
                    break;
                case 9:
                    Display_IconWrite(zone, WARM_MAX_ICON, SET);
                    break;
            }
        }
        if(BarDisplaySeep_Timer[zone] == 0)
        {
            Display_BarWrite(zone, STEP_1);
        }
        else if(Opening_Concerto[zone] == 11)
        {
            Display_BarWrite(zone, Zone_Step[zone]);
        }
        //--------------------------------
        switch(OvenKeepWarm[zone])
        {
            case WARM_1:
                Display_IconWrite(zone, WARM_MIN_ICON, SET);
                Display_IconWrite(zone, WARM_MID_ICON, RESET);
                Display_IconWrite(zone, WARM_MAX_ICON, RESET);
                Display_BarWrite(zone, 0);
                Display_ContrastWrite(zone, 10);
                break;
            case WARM_2:
                Display_IconWrite(zone, WARM_MIN_ICON, RESET);
                Display_IconWrite(zone, WARM_MID_ICON, SET);
                Display_IconWrite(zone, WARM_MAX_ICON, RESET);
                Display_BarWrite(zone, 0);
                Display_ContrastWrite(zone, 10);
                break;
            case WARM_3:
                Display_IconWrite(zone, WARM_MIN_ICON, RESET);
                Display_IconWrite(zone, WARM_MID_ICON, RESET);
                Display_IconWrite(zone, WARM_MAX_ICON, SET);
                Display_BarWrite(zone, 0);
                Display_ContrastWrite(zone, 10);
                break;
            default:
                if(Opening_Concerto[zone] == 11)
                {
                    Display_IconWrite(zone, WARM_MIN_ICON, SET);
                    Display_IconWrite(zone, WARM_MID_ICON, SET);
                    Display_IconWrite(zone, WARM_MAX_ICON, SET);
                }
                break;
        }
        //--------------------------------
    }

    Display_Show_Char[zone][0] = char1;
    Display_Show_Char[zone][1] = char2;
    Display_CharacterWrite(zone, Display_Show_Char[zone][Flag.Display_Flip]);
    Display_DotPointWrite(zone, Display_Show_Point[zone][Flag.Display_Flip]);
    Display_IconWrite(zone, TIMER_ICON, Display_Timer_Icon_Point[zone][Flag.Display_Flip]);
    Display_IconWrite(zone, BRIDGE_ICON, RESET);

#ifdef CN4_LED_PWM
    if((Zone_Step[zone]) || (Select_Zone == zone))
    {
        Led_Pwm_Set(zone, 1);
    }
    else
    {
        Led_Pwm_Set(zone, 0);
    }
#endif
}
/****************************************************************************/
void Send_Command_Uart(void) // 5 zone ok
{
    static uint8_t zone = 0;
    uint8_t uart_buffer[9];
    uint16_t crc;
    static uint8_t sweden_case_timer[NUMBER_OF_ZONE] = {0, 0, 0, 0, 0};
    static uint8_t sweden_case_begin[NUMBER_OF_ZONE] = {0, 0, 0, 0, 0};

    if(zone >= NUMBER_OF_ZONE)
    {
        zone = 0;
    }

    uart_buffer[0] = 'T';
    uart_buffer[1] = 'X';
    uart_buffer[2] = 'B';
    uart_buffer[3] = ':';

    switch(zone)
    {
        case ZONE1:
            uart_buffer[4] = 0x00;
            Select_Uart = UART1;
            CD4052_A = 0;
            CD4052_B = 1;
            break;
        case ZONE2:
            uart_buffer[4] = 0x80;
            Select_Uart = UART1;
            CD4052_A = 0;
            CD4052_B = 1;
            break;
        case ZONE3:
            uart_buffer[4] = 0x00;
            Select_Uart = UART2;
            CD4052_A = 1;
            CD4052_B = 0;
            break;
        case ZONE4:
            uart_buffer[4] = 0x80;
            Select_Uart = UART2;
            CD4052_A = 1;
            CD4052_B = 0;
            break;
        case ZONE5:
            uart_buffer[4] = 0x00;
            Select_Uart = UART3;
            CD4052_A = 1;
            CD4052_B = 1;
            break;
        default:
            break;
    }

    if(Flag.System_Pause == RESET)
    {
#ifdef PAN_DEDECT_ACTIVE
        if(Zone_Set_Step[zone] == 0 && System != SYSTEM_OFF)
        {
            uart_buffer[4] |= _050W;
        }
        else
#endif
        {
            if(Zone_Set_Step[zone] == _350W)
            {
                if(sweden_case_begin[zone] < 3)
                {
                    sweden_case_begin[zone]++;
                }
                else
                {
                    sweden_case_timer[zone]++;
                }
                switch(sweden_case_timer[zone])
                {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                        uart_buffer[4] |= _1300W;
                        break;
                    case 5:
                        sweden_case_timer[zone] = 0;
                        break;
                    default:
                        break;
                }
            }
            else if(Zone_Set_Step[zone] == _600W)
            {
                if(sweden_case_begin[zone] < 3)
                {
                    sweden_case_begin[zone]++;
                }
                else
                {
                    sweden_case_timer[zone]++;
                }
                switch(sweden_case_timer[zone])
                {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                        uart_buffer[4] |= _1500W;
                        break;
                    case 5:
                        sweden_case_timer[zone] = 0;
                        break;
                    default:
                        break;
                }
            }
            else
            {
                sweden_case_begin[zone] = 0;
                uart_buffer[4] |= Zone_Set_Step[zone];
            }
        }
    }
    crc = Calc_CRC16(uart_buffer, 5);

    uart_buffer[5] = (uint8_t)(crc >> 8);
    uart_buffer[6] = (uint8_t)(crc);

    uart_buffer[7] = '\r';
    uart_buffer[8] = '\n';

    Uart_Send_Buffer(uart_buffer, 9);

    zone++;
}
/****************************************************************************/
void Receive_Packet_Handle(Zone_t zone) // 6 zone ok
{
#ifdef PAN_DEDECT_ACTIVE
    static uint8_t dedect_stabil_count[NUMBER_OF_ZONE];
#endif
    Start_Timer(ZONE1_COMMUNICATIN_TIMER + zone, ZONE_COMMUNICATIN_TIMEOUT);
    Zone_Real_Step[zone] = Receive_Buffer[4];
    OvenTemperature[zone] = Receive_Buffer[7];
    if(Zone_Real_Step[zone] & 0x37)
    {
        BarDisplaySeep_Timer[zone] = 0;
#ifdef PAN_DEDECT_ACTIVE
        Zone_Dedect_State[zone] = 1;
        dedect_stabil_count[zone] = 3;
#endif
        Zone_NoPan_Flag[zone] = RESET;
        Start_Timer(ZONE1_PAN_TIMER + zone, PAN_TIMEOUT);
#ifdef BRIDGE_AB_ACTIVE
        if(BridgeFlag.AB == SET && zone == ZONE1)
        {
            Zone_NoPan_Flag[ZONE2] = RESET;
            Start_Timer(ZONE2_PAN_TIMER, PAN_TIMEOUT);
        }
#endif
#ifdef BRIDGE_CD_ACTIVE
        if(BridgeFlag.CD == SET && zone == ZONE4)
        {
            Zone_NoPan_Flag[ZONE3] = RESET;
            Start_Timer(ZONE3_PAN_TIMER, PAN_TIMEOUT);
        }
#endif
#ifdef BRIDGE_EF_ACTIVE
        if(Flag.Bridge_EF == SET && zone == ZONE5)
        {
            Zone_NoPan_Flag[ZONE6] = RESET;
            Start_Timer(ZONE6_PAN_TIMER, PAN_TIMEOUT);
        }
#endif
    }
#ifdef PAN_DEDECT_ACTIVE
    else if(Flag.System_Pause == RESET)
    {
        if(dedect_stabil_count[zone] == 0)
        {
            Zone_Dedect_State[zone] = 0;
        }
        else
        {
            dedect_stabil_count[zone]--;
        }
    }
#endif
    Zone_Errors[zone] = NO_ERROR;
    if(Zone_Real_Step[zone] & 0x08) // Warning Heat
    {
        Zone_Errors[zone] |= OVERHEAT;
    }
    //-------------------
    if(Receive_Buffer[5] & 0x40) // E5
    {
        Zone_Errors[zone] |= NO_CONNECTION_NTC;
    }
    if(Receive_Buffer[5] & 0x10) // E1
    {
        Zone_Errors[zone] |= EX_OVERHEAT;
    }
    if(Receive_Buffer[5] & 0x28) // E2
    {
        Zone_Errors[zone] |= IGBT_OVERHEAT;
    }
    if(Receive_Buffer[5] & 0x04) // E4
    {
        Zone_Errors[zone] |= LOW_VOLTAGE;
    }
    if(Receive_Buffer[5] & 0x02) // E3
    {
        Zone_Errors[zone] |= HIGH_VOLTAGE;
    }
    if(Receive_Buffer[5] & 0x01) // F2
    {
        Zone_Errors[zone] |= F2_ERROR;
    }
}
/****************************************************************************/
void Procces_Uart_Received(void) // 5 zone ok
{
    //uint16_t crc;

    Uart_Get_Buffer(Receive_Buffer);

    if(Receive_Buffer[0] == 'R' && Receive_Buffer[1] == 'X' && Receive_Buffer[3] == ':')
    {
        /*if(Receive_Buffer[2] == 'A')
        {
            crc = Calc_CRC16(Receive_Buffer, 7);
            if((Receive_Buffer[7] == (uint8_t)(crc >> 8)) && (Receive_Buffer[8] == (uint8_t)(crc)))
            {
                switch(Receive_Buffer[4] & 0xC0)
                {
                    case 0x00:
                        if(Select_Uart == UART1)
                        {
                            Receive_Packet_Handle(ZONE1);
                        }
                        else if(Select_Uart == UART2)
                        {
                            Receive_Packet_Handle(ZONE3);
                        }
                        else if(Select_Uart == UART3)
                        {
                            Receive_Packet_Handle(ZONE5);
                        }
                        break;
                    case 0x80:
                        if(Select_Uart == UART1)
                        {
                            Receive_Packet_Handle(ZONE2);
                        }
                        else if(Select_Uart == UART2)
                        {
                            Receive_Packet_Handle(ZONE4);
                        }
                        break;
                }
            }
        }
        else */if(Receive_Buffer[2] == 'B' && Receive_Buffer[14] == '\r' && Receive_Buffer[15] == '\n')
        {
            switch(Receive_Buffer[4] & 0xC0)
            {
                case 0x00:
                    if(Select_Uart == UART1)
                    {
                        Receive_Packet_Handle(ZONE1);
                    }
                    else if(Select_Uart == UART2)
                    {
                        Receive_Packet_Handle(ZONE3);
                    }
                    else if(Select_Uart == UART3)
                    {
                        Receive_Packet_Handle(ZONE5);
                    }
                    break;
                case 0x80:
                    if(Select_Uart == UART1)
                    {
                        Receive_Packet_Handle(ZONE2);
                    }
                    else if(Select_Uart == UART2)
                    {
                        Receive_Packet_Handle(ZONE4);
                    }
                    break;
            }
        }
    }
}
/****************************************************************************/
DEFINE_ISR(TIMER_ISR, 0x18)   // 1mSec 6 zone ok
{
    _stmaf = 0;
    _stmpf = 0;

    Uart_Ms_Tick();

    Timers_Ms_Tick();

    Fan_Control_Tick_Ms();

    Buzzer_Ms_Tick();
#ifdef CN4_LED_PWM
    Led_Pwm_Ms_Tick();
#endif
}
/****************************************************************************/
void Event_Scheduled_Timer(Timers_t timer_id) // 6 zone ok
{
    uint8_t zone, step;
#ifdef BRIDGE_AB_ACTIVE
    uint8_t i, j;
#endif
    switch(timer_id)
    {
            case_group(BOOST_TIMER):
                if(Zone_Step[timer_id - ZONE1_BOOST_TIMER] == STEP_B)
            {
                Buzzer_Beep(KEY_BEEP_MS);
                Zone_Step[timer_id - ZONE1_BOOST_TIMER] = STEP_9;
            }
            break;
            case_group(PAN_TIMER):
#ifndef TEST_MODE
                if(Zone_NoPan_Flag[timer_id - ZONE1_PAN_TIMER] == SET)
            {
                Zone_Step[timer_id - ZONE1_PAN_TIMER] = STEP_0;
                OvenKeepWarm[timer_id - ZONE1_PAN_TIMER] = NO_WARM;
                Stop_Timer(ZONE1_ALARM_TIMER + (timer_id - ZONE1_PAN_TIMER));
            }
            else
            {
                Zone_NoPan_Flag[timer_id - ZONE1_PAN_TIMER] = SET;
                Start_Timer(timer_id, PAN_EXIT_TIMEOUT);
            }
#endif
            break;
            case_group(COMMUNICATIN_TIMER):
#ifndef TEST_MODE
                Zone_Errors[timer_id - ZONE1_COMMUNICATIN_TIMER] |= NO_CONNECTION_ZONE;
            Buzzer_Beep(FAIL_BEEP_MS);
#endif
            break;
            case_group(ALARM_TIMER):
                Zone_Step[timer_id - ZONE1_ALARM_TIMER] = STEP_0;
            OvenKeepWarm[timer_id - ZONE1_ALARM_TIMER] = NO_WARM;
        case FREE_ALARM_TIMER:
            Alarm_Repeat_Counter = ALARM_REPEAT_VALUE;
            Start_Timer(ALARM_TONE_TIMER, ALARM_TONE_TIMEOUT);
            break;
        case ALARM_TONE_TIMER:
            Buzzer_Beep(ALARM_BEEP_MS);
            break;
        case SYSTEM_OFF_TIMER:
            if(System != SYSTEM_OFF)
            {
                Buzzer_Beep(KEY_BEEP_MS);
                System_Shutdown();
                Start_Timer(SYSTEM_OFF_TIMER, SYSTEM_OFF_TIMEOUT);
            }
            else
            {
                for(zone = 0; zone < NUMBER_OF_ZONE; zone++)
                {
                    Stop_Timer(ZONE1_COMMUNICATIN_TIMER + zone);
                }
                Start_Timer(UART_PROCCES_TIMER, _SEC(5)); // timer shift until power down
                Relay_Zero();
            }
            break;
        case MENU_TIMEOUT_TIMER:
            Flag.Select_Timer_Display = RESET;
            Select_Zone = ZONE_NONE;
            break;
        case UART_PROCCES_TIMER:
            Start_Timer(UART_PROCCES_TIMER, UART_PROCCES_TIMEOUT);
            Send_Command_Uart();
            break;
        case SECOND_PROCCES_TIMER:
            Start_Timer(SECOND_PROCCES_TIMER, SECOND_PROCCES_TIMEOUT);
            for(zone = 0; zone < NUMBER_OF_ZONE; zone++)
            {
                if(BarDisplaySeep_Timer[zone])
                {
                    BarDisplaySeep_Timer[zone]--;
                }
            }
            if(Alarm_Repeat_Counter)
            {
                Alarm_Repeat_Counter--;
                Buzzer_Beep(ALARM_BEEP_MS);
                Start_Timer(ALARM_TONE_TIMER, ALARM_TONE_TIMEOUT);
            }
            Fan_Procces();
            KeepWarm_Procces();
            //------------ TEST -------------
            //Display_Show_Char[DISPLAY_TIME_HIGH][0] = Display_Show_Char[DISPLAY_TIME_HIGH][1] = OvenTemperature[ZONE1] / 16;
            //Display_Show_Char[DISPLAY_TIME_LOW][0] = Display_Show_Char[DISPLAY_TIME_LOW][1] = OvenTemperature[ZONE1] % 16;
            //Start_Timer(DISPLAY_CLEAR_TIMER, _SEC(2));
            //------------ TEST -------------
            break;
        case DISPLAY_CLEAR_TIMER:
            break;
        case ZONE_STATE_PROCCES_TIMER:
            Start_Timer(ZONE_STATE_PROCCES_TIMER, ZONE_STATE_PROCCES_TIMEOUT);
            //disableinterrupt();
            for(zone = 0; zone < NUMBER_OF_ZONE; zone++)
            {
                Zone_Procces(zone);
            }
            //enableinterrupt();
            break;
        case DISPLAY_FLIP_TIMER:
            Start_Timer(DISPLAY_FLIP_TIMER, DISPLAY_FLIP_TIMEOUT);
            Flag.Display_Flip = !Flag.Display_Flip;
            break;
        case KEY_LONG_PRESS_TIMER:
#ifdef  POWER_SELECTION_ACTIVE
            if((System == SYSTEM_OFF) && (Key_Value == KEY_POWER))
            {
                PowerMenuOn = 1;
                Buzzer_Beep(KEY_BEEP_MS);
            }
#endif
            if(Key_Value == KEY_ON_OFF)
            {
                if(System == SYSTEM_OFF)
                {
                    Start_Timer(KEY_LONG_PRESS_TIMER, KEY_POWER_ICON_CHANGE_TIMEOUT);
                    System_Start();
                }
                else
                {
                    Buzzer_Beep(KEY_BEEP_MS);
                    POWER_ICON_TOGGLE();
                }
            }
            if(Key_Value == KEY_LOCK)
            {
                Select_Zone = ZONE_NONE;
                Buzzer_Beep(KEY_BEEP_MS);
                if(System == SYSTEM_ON)
                {
                    Flag.System_Locked = SET;
                    System = SYSTEM_LOCK;
                    Flag.Inflow_Setable = RESET;
                }
                else if(System == SYSTEM_LOCK)
                {
                    Flag.System_Locked = RESET;
                    Stop_Timer(DISPLAY_CLEAR_TIMER);
                    System = SYSTEM_ON;
                }
            }
#ifdef BRIDGE_AB_ACTIVE
            if(Key_Value == KEY_BRIDGEA)
            {
                Buzzer_Beep(KEY_BEEP_MS);
                Zone_Step[ZONE1] = STEP_0;
                Zone_Step[ZONE2] = STEP_0;
                if(BridgeFlag.AB)
                {
                    BridgeFlag.AB = RESET;
                    Bridge_Activate_State[0] = 0;
                }
                else
                {
                    BridgeFlag.AB = SET;
                    Bridge_Activate_State[0] = 3;
                    Start_Timer(BRIDGE_ACTIVATE_TIMER, _SEC(15)); // ignore 15 second
                }
            }
#endif
#ifdef BRIDGE_CD_ACTIVE
            if(Key_Value == KEY_BRIDGED)
            {
                Buzzer_Beep(KEY_BEEP_MS);
                Zone_Step[ZONE3] = STEP_0;
                Zone_Step[ZONE4] = STEP_0;
                if(BridgeFlag.CD)
                {
                    BridgeFlag.CD = RESET;
                    Bridge_Activate_State[1] = 0;
                }
                else
                {
                    BridgeFlag.CD = SET;
                    Bridge_Activate_State[1] = 3;
                    Start_Timer(BRIDGE_ACTIVATE_TIMER, _SEC(15)); // ignore 15 second
                }
            }
#endif
            break;
        case MULTI_KEY_PRESS_TIMER:
            System_Shutdown();
            Display_Show_Char[DISPLAY_TIME_HIGH][0] = _E;
            Display_Show_Point[DISPLAY_TIME_HIGH][0] = RESET;
            Display_Show_Char[DISPLAY_TIME_LOW][0] = _R;
            Display_Show_Point[DISPLAY_TIME_LOW][0] = RESET;
            Display_Show_Char[DISPLAY_TIME_HIGH][1] = _0;
            Display_Show_Point[DISPLAY_TIME_HIGH][1] = RESET;
            Display_Show_Char[DISPLAY_TIME_LOW][1] = _3;
            Display_Show_Point[DISPLAY_TIME_LOW][1] = RESET;
            Start_Timer(DISPLAY_CLEAR_TIMER, _SEC(2));
            Start_Timer(MULTI_KEY_PRESS_TIMER, _MSEC(300));// buzzer period
            Buzzer_Beep(KEY_BEEP_MS);
            break;
        case FAST_KEY_TIMER:
            if((System == SYSTEM_ON) && (Flag.Select_Timer_Display == SET))
            {
                Start_Timer(MENU_TIMEOUT_TIMER, MENU_TIMEOUT);
                if(Key_Value == KEY_DEC)
                {
                    Start_Timer(FAST_KEY_TIMER, FAST_KEY_TIMEOUT);
                    if(Timer_Set_Value >= 10)
                    {
                        Buzzer_Beep(KEY_BEEP_MS);
                        Timer_Set_Value -= 10;
                    }
                    else if(Timer_Set_Value != 0)
                    {
                        Buzzer_Beep(KEY_BEEP_MS);
                        Timer_Set_Value = 0;
                    }
                }
                else if(Key_Value == KEY_INC)
                {
                    Start_Timer(FAST_KEY_TIMER, FAST_KEY_TIMEOUT);
                    if(Timer_Set_Value <= 89)
                    {
                        Buzzer_Beep(KEY_BEEP_MS);
                        Timer_Set_Value += 10;
                    }
                    else if(Timer_Set_Value != 99)
                    {
                        Buzzer_Beep(KEY_BEEP_MS);
                        Timer_Set_Value = 99;
                    }
                }
            }
            else if((Key_Value == KEY_VERSION) || (Version_Show_State))
            {
                Start_Timer(FAST_KEY_TIMER, VERSION_SHOW_TIMEOUT);
                Start_Timer(DISPLAY_CLEAR_TIMER, VERSION_SHOW_TIMEOUT);
                Version_Show_State++;
                switch(Version_Show_State)
                {
                    case 0:
                    case 1:
                        Buzzer_Beep(KEY_BEEP_MS);
                        Display_Show_Char[DISPLAY_TIME_HIGH][0] = Display_Show_Char[DISPLAY_TIME_HIGH][1] = _5;
                        Display_Show_Point[DISPLAY_TIME_HIGH][0] = Display_Show_Point[DISPLAY_TIME_HIGH][1] = RESET;
                        Display_Show_Char[DISPLAY_TIME_LOW][0] = Display_Show_Char[DISPLAY_TIME_LOW][1] = _R;
                        Display_Show_Point[DISPLAY_TIME_LOW][0] = Display_Show_Point[DISPLAY_TIME_LOW][1] = RESET;
                        break;
                    case 2:
                        Display_Show_Char[DISPLAY_TIME_HIGH][0] = Display_Show_Char[DISPLAY_TIME_HIGH][1] = (SOFTWARE_VERSION / 10);
                        Display_Show_Point[DISPLAY_TIME_HIGH][0] = Display_Show_Point[DISPLAY_TIME_HIGH][1] = SET;
                        Display_Show_Char[DISPLAY_TIME_LOW][0] = Display_Show_Char[DISPLAY_TIME_LOW][1] = (SOFTWARE_VERSION % 10);
                        Display_Show_Point[DISPLAY_TIME_LOW][0] = Display_Show_Point[DISPLAY_TIME_LOW][1] = RESET;
                        break;
                    case 3:
                        Buzzer_Beep(KEY_BEEP_MS);
                        Display_Show_Char[DISPLAY_TIME_HIGH][0] = Display_Show_Char[DISPLAY_TIME_HIGH][1] = _H;
                        Display_Show_Point[DISPLAY_TIME_HIGH][0] = Display_Show_Point[DISPLAY_TIME_HIGH][1] = RESET;
                        Display_Show_Char[DISPLAY_TIME_LOW][0] = Display_Show_Char[DISPLAY_TIME_LOW][1] = _R;
                        Display_Show_Point[DISPLAY_TIME_LOW][0] = Display_Show_Point[DISPLAY_TIME_LOW][1] = RESET;
                        break;
                    default:
                        Version_Show_State = 0;
                        Display_Show_Char[DISPLAY_TIME_HIGH][0] = Display_Show_Char[DISPLAY_TIME_HIGH][1] = (HARDWARE_VERSION / 10);
                        Display_Show_Point[DISPLAY_TIME_HIGH][0] = Display_Show_Point[DISPLAY_TIME_HIGH][1] = SET;
                        Display_Show_Char[DISPLAY_TIME_LOW][0] = Display_Show_Char[DISPLAY_TIME_LOW][1] = (HARDWARE_VERSION % 10);
                        Display_Show_Point[DISPLAY_TIME_LOW][0] = Display_Show_Point[DISPLAY_TIME_LOW][1] = RESET;
                        Stop_Timer(FAST_KEY_TIMER);
                        break;
                }
            }
            break;
        case POWER_LIMIT_PROCCES_TIMER:
            Start_Timer(POWER_LIMIT_PROCCES_TIMER, POWER_LIMIT_PROCCES_TIMEOUT);
            Power_Limit_Procces();
            break;
        case TIME_DISPLAY_PROCCES_TIMER:
            Start_Timer(TIME_DISPLAY_PROCCES_TIMER, TIME_DISPLAY_PROCCES_TIMEOUT);
            //disableinterrupt();
            Time_Display_Procces();
            //enableinterrupt();
            break;
            case_group(POWER_REDUCTION_TIMER):
                zone = timer_id - ZONE1_POWER_REDUCTION_TIMER;
            if(Zone_Step[zone] >= STEP_9)
            {
                Start_Timer(timer_id, POWER_REDUCTION_TIMEOUT);
                if(Zone_Reduction[zone] == 0)
                {
                    Zone_Reduction[zone] = 2;
                }
                else if(Zone_Reduction[zone] == 2)
                {
                    Zone_Reduction[zone] = 3;
                }
            }
            break;
#ifdef IRDA_CONTROL_ACTIVE
        case IRDA_PROCCES_TIMER:
        {
            static uint8_t irda_status = 0;
            Start_Timer(IRDA_PROCCES_TIMER, IRDA_PROCCES_TIMEOUT);
            if(Select_Zone != ZONE_NONE)
            {
                break;
            }
            else if(irda_status == 0)
            {
                if(Total_Power >= 100)
                {
                    Irda_Send(INCREASE);
                    irda_status = 1;
                }
            }
            else if(irda_status == 1)
            {
                if(Total_Power == 0)
                {
                    Irda_Send(POWER_OFF);
                    irda_status = 0;
                }
                else if(Total_Power >= 2000)
                {
                    Irda_Send(INCREASE);
                    irda_status = 2;
                }
            }
            else if(irda_status == 2)
            {
                if(Total_Power == 0)
                {
                    Irda_Send(POWER_OFF);
                    irda_status = 0;
                }
                else if(Total_Power >= 3000)
                {
                    Irda_Send(INCREASE);
                    irda_status = 3;
                }
                else if(Total_Power < 2000)
                {
                    Irda_Send(DECREASE);
                    irda_status = 1;
                }
            }
            else
            {
                if(Total_Power == 0)
                {
                    Irda_Send(POWER_OFF);
                    irda_status = 0;
                }
                else if(Total_Power < 3000)
                {
                    Irda_Send(DECREASE);
                    irda_status = 2;
                }
            }
            break;
        }
#endif
        case SYSTEM_SAFETY_TIMER:
            if(System != SYSTEM_OFF)
            {
                switch(Safety_Off_Count)
                {
                    case 0:
                        Start_Timer(SYSTEM_SAFETY_TIMER, _MIN(30)); // 90 min
                        step = STEP_9;
                        break;
                    case 1:
                        Start_Timer(SYSTEM_SAFETY_TIMER, _MIN(60)); // 120 min
                        step = STEP_7;
                        break;
                    case 2:
                    case 3:
                        Start_Timer(SYSTEM_SAFETY_TIMER, _MIN(90)); // 180-270 min
                        step = STEP_4;
                        break;
                    default:
                        step = STEP_1; // 360 min
                        break;
                }
                for(zone = 0; zone < NUMBER_OF_ZONE; zone++)
                {
                    if(Zone_Step[zone] >= step)
                    {
                        Buzzer_Beep(KEY_BEEP_MS);
                        System_Shutdown();
                        Stop_Timer(SYSTEM_SAFETY_TIMER);
                        break;
                    }
                }
                Safety_Off_Count++;
            }
            break;
        case BRIDGE_ACTIVATE_TIMER:
#ifdef BRIDGE_AB_ACTIVE
#ifdef PAN_DEDECT_ACTIVE
            Start_Timer(BRIDGE_ACTIVATE_TIMER, BRIDGE_ACTIVATE_TIMEOUT);
            for(zone = 0; zone < NUMBER_OF_BRIDGE; zone++)
            {
                i = (zone * 2);
                j = i + 1;
                switch(Bridge_Activate_State[zone])
                {
                    case 0:
                        if((Zone_Dedect_State[i] == 0) &&
                                (Zone_Dedect_State[j] == 0))
                        {
                            Bridge_Activate_State[zone] = 1;
                        }
                        break;
                    case 1:
                        if((Zone_Dedect_State[i] == 1) ||
                                (Zone_Dedect_State[j] == 1))
                        {
                            Bridge_Activate_State[zone] = 2;
                        }
                        break;
                    case 2:
                        if((Zone_Dedect_State[i] == 1) &&
                                (Zone_Dedect_State[j] == 1))
                        {
                            BridgeFlag.Value |= (1 << zone); // releated SET
                            BarDisplaySeep_Timer[i] = 0;
                            BarDisplaySeep_Timer[j] = 0;
                            OvenKeepWarm[i] = NO_WARM;
                            OvenKeepWarm[j] = NO_WARM;
                            Zone_Step[i] = STEP_0;
                            Zone_Step[j] = STEP_0;
                            Bridge_Activate_State[zone] = 3;
                        }
                        else
                        {
                            Bridge_Activate_State[zone] = 0;
                        }
                    case 3:
                        if((Zone_Dedect_State[i] == 0) ||
                                (Zone_Dedect_State[j] == 0))
                        {
                            if(BridgeFlag.Value & (1 << zone))
                            {
                                BridgeFlag.Value &= ~(1 << zone); // releated RESET
                                BarDisplaySeep_Timer[i] = 0;
                                BarDisplaySeep_Timer[j] = 0;
                                OvenKeepWarm[i] = NO_WARM;
                                OvenKeepWarm[j] = NO_WARM;
                                Zone_Step[i] = STEP_0;
                                Zone_Step[j] = STEP_0;
                            }
                            Bridge_Activate_State[zone] = 0;
                        }
                        break;
                }
            }
#endif
#endif
            break;
        case KEY_SEARCH_TIMER:
            Start_Timer(KEY_SEARCH_TIMER, KEY_SEARCH_TIMEOUT);
            Key_Procces();
            Display_Refresh();
            break;
        default:
            break;
    }
}
/****************************************************************************/
void Key_Procces(void) // 5 zone ok
{
    uint32_t temp32_t, temp32_a, temp32_b, temp32_c;
    uint8_t i, j;

    Key_Value = 0;
    temp32_a = 0;
    temp32_b = 0;
    temp32_c = 0;
    j = 0;
    //---------- exKey Read ---------
    if(i2cTouchKey_Read(0xA8, &temp32_a))
    {
        temp32_t = 1;
        for(i = 0; i < 18 ; i++)
        {
            if(temp32_a & temp32_t)
            {
                Key_Value = TouchKey_Table_AB[i];
                j++;
            }
            temp32_t <<= 1;
        }
    }
    if(i2cTouchKey_Read(0xB8, &temp32_b))
    {
        temp32_t = 1;
        for(i = 0; i < 18 ; i++)
        {
            if(temp32_b & temp32_t)
            {
                Key_Value = TouchKey_Table_EC[i];
                j++;
            }
            temp32_t <<= 1;
        }
    }
    if(i2cTouchKey_Read(0xC8, &temp32_c))
    {
        temp32_t = 1;
        for(i = 0; i < 16 ; i++)
        {
            if(temp32_c & temp32_t)
            {
                Key_Value = TouchKey_Table_D[i];
                j++;
            }
            temp32_t <<= 1;
        }
    }
    //--------------------------------
    if(j == 2) // multi keys
    {
        switch(Key_Value)
        {
            case KEY_SA1:
                Key_Value = KEY_SA2;
                break;
            case KEY_SA3:
                Key_Value = KEY_SA4;
                break;
            case KEY_SA5:
                Key_Value = KEY_SA6;
                break;
            case KEY_SA7:
                Key_Value = KEY_SA8;
                break;
            case KEY_SB1:
                Key_Value = KEY_SB2;
                break;
            case KEY_SB3:
                Key_Value = KEY_SB4;
                break;
            case KEY_SB5:
                Key_Value = KEY_SB6;
                break;
            case KEY_SB7:
                Key_Value = KEY_SB8;
                break;
            case KEY_SC1:
                Key_Value = KEY_SC2;
                break;
            case KEY_SC3:
                Key_Value = KEY_SC4;
                break;
            case KEY_SC5:
                Key_Value = KEY_SC6;
                break;
            case KEY_SC7:
                Key_Value = KEY_SC8;
                break;
            case KEY_SD3:
                Key_Value = KEY_SD2;
                break;
            case KEY_SD5:
                Key_Value = KEY_SD4;
                break;
            case KEY_SD7:
                Key_Value = KEY_SD6;
                break;
            case KEY_SD9:
                Key_Value = KEY_SD8;
                break;
            case KEY_SE1:
                Key_Value = KEY_SE2;
                break;
            case KEY_SE3:
                Key_Value = KEY_SE4;
                break;
            case KEY_SE5:
                Key_Value = KEY_SE6;
                break;
            case KEY_SE7:
                Key_Value = KEY_SE8;
                break;
            default:
                break;
        }
        //---- Version Case -----
        if((System == SYSTEM_OFF) && ((temp32_c & 0x3) == 0x3))
        {
            Key_Value = KEY_VERSION;
        }
#ifdef  POWER_SELECTION_ACTIVE
        if((temp32_c & 0x21) == 0x21)
        {
            Key_Value = KEY_POWER;
        }
#endif
        //-----------------------
    }
    if(j > 2)
    {
        Key_Value = KEY_FAIL;
    }
    //---- Bridge case -----
    if((temp32_a & 0xFE) && (temp32_a & 0x1FC00))
    {
        Key_Value = KEY_BRIDGEA;
    }
    if((temp32_c & 0x1FC0) && (temp32_b & 0xFE))
    {
        Key_Value = KEY_BRIDGED;
    }
#ifdef  POWER_SELECTION_ACTIVE
    if(PowerMenuOn)
    {
        Display_Show_Char[DISPLAY_TIME_LOW][0] = Display_Show_Char[DISPLAY_TIME_LOW][1] =   PowerLimitTable[PowerSel] % 10;
        Display_Show_Char[DISPLAY_TIME_HIGH][0]   = Display_Show_Char[DISPLAY_TIME_HIGH][1] = PowerLimitTable[PowerSel] / 10;
        Start_Timer(DISPLAY_CLEAR_TIMER, _MSEC(500));
    }
#endif
    //-------------------
    if(Key_Value == 0)
    {
        if(Flag.First_Pressed == SET) // Key Release !
        {
            Flag.First_Pressed = RESET;
            Alarm_Repeat_Counter = 0;
        }
        Stop_Timer(KEY_LONG_PRESS_TIMER);
        Stop_Timer(MULTI_KEY_PRESS_TIMER);
    }
    else if(Flag.First_Pressed == RESET) // tounch keys
    {
#ifdef  POWER_SELECTION_ACTIVE
        if(PowerMenuOn)
        {
            if(Key_Value == KEY_ON_OFF)
            {
                PowerMenuOn = 0;
                Buzzer_Beep(FAIL_BEEP_MS);
            }
            else if(Key_Value == KEY_PAUSE)
            {
                Int_Eeprom_Write(PowerLimitTable[PowerSel]);
                Total_Power_Limit = (PowerLimitTable[PowerSel] * 100);
                PowerMenuOn = 0;
                Buzzer_Beep(KEY_BEEP_MS);
            }
            else if(Key_Value == KEY_INC)
            {
                PowerSel++;
                Buzzer_Beep(KEY_BEEP_MS);
            }
            else if(Key_Value == KEY_DEC)
            {
                PowerSel--;
                Buzzer_Beep(KEY_BEEP_MS);
            }
            if((sizeof(PowerLimitTable) - 1) <= PowerSel)
            {
                PowerSel = 0;
            }
        }
#endif
        Flag.First_Pressed = SET;
        Safety_Off_Count = 0;
        Start_Timer(KEY_LONG_PRESS_TIMER, KEY_LONG_PRESS_TIMEOUT);
        Start_Timer(MULTI_KEY_PRESS_TIMER, MULTI_KEY_PRESS_TIMEOUT);
        Start_Timer(SYSTEM_OFF_TIMER, SYSTEM_OFF_TIMEOUT);
        Start_Timer(SYSTEM_SAFETY_TIMER, SYSTEM_SAFETY_TIMEOUT);// 90min
        Start_Timer(MENU_TIMEOUT_TIMER, MENU_TIMEOUT); // for key sync.
        Start_Timer(FAST_KEY_TIMER, FAST_KEY_TIMEOUT); // for timer
        if(System == SYSTEM_LOCK)
        {
            if(Key_Value == KEY_ON_OFF)
            {
                Buzzer_Beep(KEY_BEEP_MS);
                System_Shutdown();
            }
        }
        else if(System == SYSTEM_ON)
        {
            if(Flag.System_Pause == SET)
            {
                switch(Key_Value)
                {
                    case KEY_ON_OFF:
                        Buzzer_Beep(KEY_BEEP_MS);
                        Flag.System_Pause = RESET;
                        System_Shutdown();
                        break;
                    case KEY_PAUSE:
                        Buzzer_Beep(KEY_BEEP_MS);
                        Select_Zone = ZONE_NONE;
                        Flag.System_Pause = RESET;
                        Start_Timer(BRIDGE_ACTIVATE_TIMER, _SEC(5)); // ignore 5 second
                        break;
                    default:
                        break;
                }
            }
            else
            {
                switch(Key_Value)
                {
                    case KEY_ON_OFF:
                        Buzzer_Beep(KEY_BEEP_MS);
                        System_Shutdown();
                        break;
                    case KEY_WARM_A:
                        Buzzer_Beep(KEY_BEEP_MS);
                        Select_Zone = ZONE_NONE;
                        OvenKeepWarm[ZONE1]++;
                        Zone_Step[ZONE1] = STEP_0;
                        BarDisplaySeep_Timer[ZONE1] = 0;
                        if(OvenKeepWarm[ZONE1] == NUMBER_OF_WARM)
                        {
                            OvenKeepWarm[ZONE1] = NO_WARM;
                        }
                        KeepWarm_Procces();
                        break;
                    case KEY_WARM_B:
                        Buzzer_Beep(KEY_BEEP_MS);
                        Select_Zone = ZONE_NONE;
                        OvenKeepWarm[ZONE2]++;
                        Zone_Step[ZONE2] = STEP_0;
                        BarDisplaySeep_Timer[ZONE2] = 0;
                        if(OvenKeepWarm[ZONE2] == NUMBER_OF_WARM)
                        {
                            OvenKeepWarm[ZONE2] = NO_WARM;
                        }
#ifdef BRIDGE_AB_ACTIVE
                        if(BridgeFlag.AB == SET)
                        {
                            Zone_Step[ZONE1] = STEP_0;
                            OvenKeepWarm[ZONE1] = OvenKeepWarm[ZONE2];
                        }
#endif
                        KeepWarm_Procces();
                        break;
                    case KEY_WARM_C:
                        Buzzer_Beep(KEY_BEEP_MS);
                        Select_Zone = ZONE_NONE;
                        OvenKeepWarm[ZONE3]++;
                        BarDisplaySeep_Timer[ZONE3] = 0;
                        Zone_Step[ZONE3] = STEP_0;
                        if(OvenKeepWarm[ZONE3] == NUMBER_OF_WARM)
                        {
                            OvenKeepWarm[ZONE3] = NO_WARM;
                        }
#ifdef BRIDGE_CD_ACTIVE
                        if(BridgeFlag.CD == SET)
                        {
                            Zone_Step[ZONE4] = STEP_0;
                            OvenKeepWarm[ZONE4] = OvenKeepWarm[ZONE3];
                        }
#endif
                        KeepWarm_Procces();
                        break;
                    case KEY_WARM_D:
                        Buzzer_Beep(KEY_BEEP_MS);
                        Select_Zone = ZONE_NONE;
                        OvenKeepWarm[ZONE4]++;
                        Zone_Step[ZONE4] = STEP_0;
                        BarDisplaySeep_Timer[ZONE4] = 0;
                        if(OvenKeepWarm[ZONE4] == NUMBER_OF_WARM)
                        {
                            OvenKeepWarm[ZONE4] = NO_WARM;
                        }
                        KeepWarm_Procces();
                        break;
                    case KEY_WARM_E:
                        Buzzer_Beep(KEY_BEEP_MS);
                        Select_Zone = ZONE_NONE;
                        OvenKeepWarm[ZONE5]++;
                        Zone_Step[ZONE5] = STEP_0;
                        BarDisplaySeep_Timer[ZONE5] = 0;
                        if(OvenKeepWarm[ZONE5] == NUMBER_OF_WARM)
                        {
                            OvenKeepWarm[ZONE5] = NO_WARM;
                        }
                        KeepWarm_Procces();
                        break;
                    case KEY_LOCK:
                        Buzzer_Beep(KEY_BEEP_MS);
                        Select_Zone = ZONE_NONE;
                        break;
                    case KEY_PAUSE:
                        Buzzer_Beep(KEY_BEEP_MS);
                        Select_Zone = ZONE_NONE;
                        Flag.System_Pause = SET;
                        break;
                    case KEY_DEC:
                        Buzzer_Beep(KEY_BEEP_MS);
                        if(Timer_Set_Value)
                        {
                            Timer_Set_Value--;
                        }
                        if(Alarm_Repeat_Counter)
                        {
                            Alarm_Repeat_Counter = 0;
                        }
                        else if(Flag.Select_Timer_Display == RESET)
                        {
                            Flag.Display_Flip = RESET;
                            Start_Timer(DISPLAY_FLIP_TIMER, DISPLAY_FLIP_TIMEOUT); // for key sync.
                            if(Select_Zone != ZONE_NONE)
                            {
                                if(Zone_Step[Select_Zone] > STEP_0)
                                {
                                    Flag.Select_Timer_Display = SET;
                                }
                            }
                            else
                            {
                                Flag.Select_Timer_Display = SET;
                            }
                            Timer_Set_Value = DEFAULT_TIME_VALUE;
                        }
                        break;
                    case KEY_INC:
                        Buzzer_Beep(KEY_BEEP_MS);
                        if(Timer_Set_Value < 99)
                        {
                            Timer_Set_Value++;
                        }
                        if(Alarm_Repeat_Counter)
                        {
                            Alarm_Repeat_Counter = 0;
                        }
                        else if(Flag.Select_Timer_Display == RESET)
                        {
                            Flag.Display_Flip = RESET;
                            Start_Timer(DISPLAY_FLIP_TIMER, DISPLAY_FLIP_TIMEOUT); // for key sync.
                            if(Select_Zone != ZONE_NONE)
                            {
                                if(Zone_Step[Select_Zone] > STEP_0)
                                {
                                    Flag.Select_Timer_Display = SET;
                                }
                            }
                            else
                            {
                                Flag.Select_Timer_Display = SET;
                            }
                            Timer_Set_Value = DEFAULT_TIME_VALUE;
                        }
                        break;
                    default:
                        break;
                }
            }
            Alarm_Repeat_Counter = 0;
        }
    }
    else
    {
        if(System == SYSTEM_ON)
        {
            Start_Timer(MENU_TIMEOUT_TIMER, MENU_TIMEOUT); // for key sync.
            Slider_Value = 0;
            //Select_Zone = ZONE_NONE;
            switch(Key_Value)
            {
                case KEY_SA0:
                    Select_Zone = ZONE1;
                    Slider_Value = 0;
                    break;
                case KEY_SB0:
                    Select_Zone = ZONE2;
                    Slider_Value = 0;
                    break;
                case KEY_SC0:
                    Select_Zone = ZONE3;
                    Slider_Value = 0;
                    break;
                case KEY_SD0:
                    Select_Zone = ZONE4;
                    Slider_Value = 0;
                    break;
                case KEY_SE0:
                    Select_Zone = ZONE5;
                    Slider_Value = 0;
                    break;
                case KEY_SA1:
                    Select_Zone = ZONE1;
                    Slider_Value = 1;
                    break;
                case KEY_SB1:
                    Select_Zone = ZONE2;
                    Slider_Value = 1;
                    break;
                case KEY_SC1:
                    Select_Zone = ZONE3;
                    Slider_Value = 1;
                    break;
                case KEY_SD1:
                    Select_Zone = ZONE4;
                    Slider_Value = 1;
                    break;
                case KEY_SE1:
                    Select_Zone = ZONE5;
                    Slider_Value = 1;
                    break;
                case KEY_SA2:
                    Select_Zone = ZONE1;
                    Slider_Value = 2;
                    break;
                case KEY_SB2:
                    Select_Zone = ZONE2;
                    Slider_Value = 2;
                    break;
                case KEY_SC2:
                    Select_Zone = ZONE3;
                    Slider_Value = 2;
                    break;
                case KEY_SD2:
                    Select_Zone = ZONE4;
                    Slider_Value = 2;
                    break;
                case KEY_SE2:
                    Select_Zone = ZONE5;
                    Slider_Value = 2;
                    break;
                case KEY_SA3:
                    Select_Zone = ZONE1;
                    Slider_Value = 3;
                    break;
                case KEY_SB3:
                    Select_Zone = ZONE2;
                    Slider_Value = 3;
                    break;
                case KEY_SC3:
                    Select_Zone = ZONE3;
                    Slider_Value = 3;
                    break;
                case KEY_SD3:
                    Select_Zone = ZONE4;
                    Slider_Value = 3;
                    break;
                case KEY_SE3:
                    Select_Zone = ZONE5;
                    Slider_Value = 3;
                    break;
                case KEY_SA4:
                    Select_Zone = ZONE1;
                    Slider_Value = 4;
                    break;
                case KEY_SB4:
                    Select_Zone = ZONE2;
                    Slider_Value = 4;
                    break;
                case KEY_SC4:
                    Select_Zone = ZONE3;
                    Slider_Value = 4;
                    break;
                case KEY_SD4:
                    Select_Zone = ZONE4;
                    Slider_Value = 4;
                    break;
                case KEY_SE4:
                    Select_Zone = ZONE5;
                    Slider_Value = 4;
                    break;
                case KEY_SA5:
                    Select_Zone = ZONE1;
                    Slider_Value = 5;
                    break;
                case KEY_SB5:
                    Select_Zone = ZONE2;
                    Slider_Value = 5;
                    break;
                case KEY_SC5:
                    Select_Zone = ZONE3;
                    Slider_Value = 5;
                    break;
                case KEY_SD5:
                    Select_Zone = ZONE4;
                    Slider_Value = 5;
                    break;
                case KEY_SE5:
                    Select_Zone = ZONE5;
                    Slider_Value = 5;
                    break;
                case KEY_SA6:
                    Select_Zone = ZONE1;
                    Slider_Value = 6;
                    break;
                case KEY_SB6:
                    Select_Zone = ZONE2;
                    Slider_Value = 6;
                    break;
                case KEY_SC6:
                    Select_Zone = ZONE3;
                    Slider_Value = 6;
                    break;
                case KEY_SD6:
                    Select_Zone = ZONE4;
                    Slider_Value = 6;
                    break;
                case KEY_SE6:
                    Select_Zone = ZONE5;
                    Slider_Value = 6;
                    break;
                case KEY_SA7:
                    Select_Zone = ZONE1;
                    Slider_Value = 7;
                    break;
                case KEY_SB7:
                    Select_Zone = ZONE2;
                    Slider_Value = 7;
                    break;
                case KEY_SC7:
                    Select_Zone = ZONE3;
                    Slider_Value = 7;
                    break;
                case KEY_SD7:
                    Select_Zone = ZONE4;
                    Slider_Value = 7;
                    break;
                case KEY_SE7:
                    Select_Zone = ZONE5;
                    Slider_Value = 7;
                    break;
                case KEY_SA8:
                    Select_Zone = ZONE1;
                    Slider_Value = 8;
                    break;
                case KEY_SB8:
                    Select_Zone = ZONE2;
                    Slider_Value = 8;
                    break;
                case KEY_SC8:
                    Select_Zone = ZONE3;
                    Slider_Value = 8;
                    break;
                case KEY_SD8:
                    Select_Zone = ZONE4;
                    Slider_Value = 8;
                    break;
                case KEY_SE8:
                    Select_Zone = ZONE5;
                    Slider_Value = 8;
                    break;
                case KEY_SA9:
                    Select_Zone = ZONE1;
                    Slider_Value = 9;
                    break;
                case KEY_SB9:
                    Select_Zone = ZONE2;
                    Slider_Value = 9;
                    break;
                case KEY_SC9:
                    Select_Zone = ZONE3;
                    Slider_Value = 9;
                    break;
                case KEY_SD9:
                    Select_Zone = ZONE4;
                    Slider_Value = 9;
                    break;
                case KEY_SE9:
                    Select_Zone = ZONE5;
                    Slider_Value = 9;
                    break;
                case KEY_SAA:
                    Select_Zone = ZONE1;
                    Slider_Value = 10;
                    break;
                case KEY_SBA:
                    Select_Zone = ZONE2;
                    Slider_Value = 10;
                    break;
                case KEY_SCA:
                    Select_Zone = ZONE3;
                    Slider_Value = 10;
                    break;
                case KEY_SDA:
                    Select_Zone = ZONE4;
                    Slider_Value = 10;
                    break;
                case KEY_SEA:
                    Select_Zone = ZONE5;
                    Slider_Value = 10;
                    break;
                default:
                    break;
            }
#ifdef BRIDGE_AB_ACTIVE
            if(BridgeFlag.AB == SET && Select_Zone == ZONE2)
            {
                Select_Zone = ZONE1;
            }
#endif
#ifdef BRIDGE_CD_ACTIVE
            if(BridgeFlag.CD == SET && Select_Zone == ZONE3)
            {
                Select_Zone = ZONE4;
            }
#endif
            if(Slider_Value)
            {
                if(Slider_Value == 10)
                {
                    Start_Timer(ZONE1_BOOST_TIMER + Select_Zone, BOOST_TIMEOUT);
                }
                Flag.Select_Timer_Display = RESET;
                Zone_NoPan_Flag[ZONE1 + Select_Zone] = RESET;
                Start_Timer(ZONE1_PAN_TIMER + Select_Zone, PAN_TIMEOUT);
            }
        }
    }
}
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
