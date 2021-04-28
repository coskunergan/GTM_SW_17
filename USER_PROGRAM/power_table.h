/*
 *  Power Table Map Headers
 *
 *  Created on: Apr 29, 2020
 *
 *  Author: Coskun ERGAN
 */


#define  _050W     (1)     //50W       
#define  _100W     (2)     //75W
#define  _150W     (3)     //100W
#define  _200W     (4)     //150W
#define  _250W     (5)     //200W
#define  _300W     (6)     //250W
#define  _350W     (7)     //350W      
#define  _600W     (8)     //600W      
#define  _800W     (9)     //800W    
//--------------------------
#define  _1000W     (10)
#define  _1100W     (11)
#define  _1200W     (12)
#define  _1300W     (13)
#define  _1400W     (14)
#define  _1500W     (15)
#define  _1600W     (16)
#define  _1700W     (17)
#define  _1800W     (18)
#define  _1900W     (19)
#define  _2000W     (20)
#define  _2100W     (21)
#define  _2200W     (22)
#define  _2300W     (23)
#define  _2400W     (24)
#define  _2500W     (25)
#define  _2600W     (26)
#define  _2700W     (27)
#define  _2800W     (28)
#define  _2900W     (29)
#define  _3000W     (30)
#define  _3100W     (31)
#define  _3200W     (32)
#define  _3300W     (33)

#define NUMBER_OF_REGION 3
#define POWER_TABLE_REGION 	\
/*Region 1*/         3600,  \
/*Region 2*/         3600,  \
/*Region 3*/         3600

// 0x40 Sol Alt Buyuk ocak 180
#define POWER_TABLE_ZONE1 	\
/*0*/                   0,  \
/*1*/               _100W,  \
/*2*/               _150W,  \
/*3*/               _200W,  \
/*4*/               _250W,  \
/*5*/               _350W,  \
/*6*/               _600W,  \
/*7*/               _1300W, \
/*8*/               _1600W, \
/*9*/               _2100W, \
/*P*/               _2900W, \
/*10min*/           _2000W, \
/*20min*/           _1600W

//  0xC0 Sol Ust Kucuk ocak 160
#define POWER_TABLE_ZONE2 	\
/*0*/                   0,  \
/*1*/               _100W,  \
/*2*/               _150W,  \
/*3*/               _200W,  \
/*4*/               _250W,  \
/*5*/               _350W,  \
/*6*/               _600W,  \
/*7*/               _1000W, \
/*8*/               _1300W, \
/*9*/               _1500W, \
/*P*/               _2000W, \
/*10min*/           _1300W, \
/*20min*/           _1000W

//  0x80 Sag Ust kucuk ocak 160
#define POWER_TABLE_ZONE3 	\
/*0*/                   0,  \
/*1*/               _100W,  \
/*2*/               _150W,  \
/*3*/               _200W,  \
/*4*/               _250W,  \
/*5*/               _350W,  \
/*6*/               _600W,  \
/*7*/               _1000W, \
/*8*/               _1300W, \
/*9*/               _1500W, \
/*P*/               _2000W, \
/*10min*/           _1300W, \
/*20min*/           _1300W

// 0x00 Sag alt Buyuk ocak 180
#define POWER_TABLE_ZONE4 	\
/*0*/                   0,  \
/*1*/               _100W,  \
/*2*/               _150W,  \
/*3*/               _200W,  \
/*4*/               _250W,  \
/*5*/               _350W,  \
/*6*/               _600W,  \
/*7*/               _1300W, \
/*8*/               _1600W, \
/*9*/               _2100W, \
/*P*/               _2900W, \
/*10min*/           _2000W, \
/*20min*/           _1600W

// 0x00 orta Buyuk ocak 210
#define POWER_TABLE_ZONE5 	\
/*0*/                   0,  \
/*1*/               _100W,  \
/*2*/               _150W,  \
/*3*/               _200W,  \
/*4*/               _250W,  \
/*5*/               _350W,  \
/*6*/               _600W,  \
/*7*/               _1300W, \
/*8*/               _1600W, \
/*9*/               _2100W, \
/*P*/               _3100W, \
/*10min*/           _2000W, \
/*20min*/           _1600W

// Bridge Power = 2x
#define POWER_TABLE_BRIDGE 	\
/*0*/                   0,  \
/*1*/               _100W,  \
/*2*/               _150W,  \
/*3*/               _250W,  \
/*4*/               _300W,  \
/*5*/               _350W,  \
/*6*/               _600W,  \
/*7*/               _1000W, \
/*8*/               _1300W, \
/*9*/               _1500W, \
/*P*/               _1800W, \
/*10min*/           _1500W, \
/*20min*/           _1300W

