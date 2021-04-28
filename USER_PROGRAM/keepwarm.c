/*
 *  Keep Warm Mode Control Library
 *
 *  Created on: Jan 13, 2021
 *
 *  Author: Coskun ERGAN
 */

#include "keepwarm.h"

const uint8_t Degree[][5]   =
{
    {0},
    {1, 13, 15, 20, 255}, //50¡À5% ADv=20/48¡æ=56¡æ
    {1, 13, 20, 29, 255}, //70¡À5% ADv=25/55¡æ=66¡æ
    {1, 13, 29, 45, 255}, //85¡À5% ADu=30/60¡æ=75¡æ
    {0},
};
extern Warm_t OvenKeepWarm[];
extern uint8_t OvenTemperature[];
extern Zone_Step_t Zone_Step[];
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
void KeepWarm_Procces(void) // 6 zone ok
{
    uint8_t zone;
    uint8_t temp;

    for(zone = 0; zone <= NUMBER_OF_ZONE; zone++)
    {
        switch(OvenKeepWarm[zone])
        {
            case WARM_1://50¡À5¡æ
            {
                temp = OvenTemperature[zone];
                if((Degree[1][0] <= temp) && (temp < Degree[1][1]))
                {
                    Zone_Step[zone] = STEP_7;
                }
                else if((Degree[1][1] <= temp) && (temp < Degree[1][2]))
                {
                    Zone_Step[zone] = STEP_5;
                }
                else if((Degree[1][2] <= temp) && (temp < Degree[1][3]))
                {
                    Zone_Step[zone] = STEP_4;
                }
                // else if((Degree[1][3] <= temp) && (temp < Degree[1][4]))
                // {
                //     Zone_Step[zone] = STEP_1;
                // }
                else
                {
                    Zone_Step[zone] = STEP_1;
                }
            }
            break;
            case WARM_2://70¡À5¡æ
            {
                temp = OvenTemperature[zone];
                if((Degree[2][0] <= temp) && (temp < Degree[2][1]))
                {
                    Zone_Step[zone] = STEP_7;
                }
                else if((Degree[2][1] <= temp) && (temp < Degree[2][2]))
                {
                    Zone_Step[zone] = STEP_5;
                }
                else if((Degree[2][2] <= temp) && (temp < Degree[2][3]))
                {
                    Zone_Step[zone] = STEP_4;
                }
                // else if((Degree[2][3] <= temp) && (temp < Degree[2][4]))
                // {
                //     Zone_Step[zone] = STEP_1;
                // }
                else
                {
                    Zone_Step[zone] = STEP_1;
                }
            }
            break;
            case WARM_3://85¡À5¡æ
            {
                temp = OvenTemperature[zone];
                if((Degree[3][0] <= temp) && (temp < Degree[3][1]))
                {
                    Zone_Step[zone] = STEP_7;
                }
                else if((Degree[3][1] <= temp) && (temp < Degree[3][2]))
                {
                    Zone_Step[zone] = STEP_5;
                }
                else if((Degree[3][2] <= temp) && (temp < Degree[3][3]))
                {
                    Zone_Step[zone] = STEP_4;
                }
                // else if((Degree[3][3] <= temp) && (temp < Degree[3][4]))
                // {
                //     Zone_Step[zone] = STEP_1;
                // }
                else
                {
                    Zone_Step[zone] = STEP_1;
                }
            }
            break;
            default:
                break;
        }
    }
}
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
