
/*
 *  Define Pin Map Headers
 *
 *  Created on: Apr 25, 2020
 *
 *  Author: Coskun ERGAN
 */

#define SOFTWARE_VERSION  11
#define HARDWARE_VERSION  10

//---------------------------
#define DEFAULT_POWER_LIMIT  7200
//---------------------------

//!!!!!!!!!!!!!!!!!!!!!!!!
//#define TEST_MODE
//!!!!!!!!!!!!!!!!!!!!!!!!

//#define CN4_LED_PWM
//#define FAN_SWAP_ACTIVE // normal ITS slider da bu satir kapali olmali
#define BRIDGE_AB_ACTIVE
#define BRIDGE_CD_ACTIVE
//#define BRIDGE_EF_ACTIVE  // only 6 zone future

//#define IRDA_CONTROL_ACTIVE
#define PAN_DEDECT_ACTIVE

//---------------------------
#define NUMBER_OF_BRIDGE 2 // aktif olmasa bile bridge opsiyon degeri girilmeli!
//---------------------------

#define _MSEC(x)  ((uint16_t)x/100)
#define _SEC(x)  ((uint16_t)x*10)
#define _MIN(x)  (_SEC(x)*60)

#define PWM_595_CLK _pa2
#define PWM_595_DTA _pa0

#define IRDA_PIN   

#define CD4052_A         _pc5
#define CD4052_B         _pc4

//PBS1  PBS17 PBS16 PBS15 PBS14 || PBS13 PBS12 PBS11 PBS10
//          PB7         PB6            PB5         PB4
#define BEEP_ON       _pbs11=0;_pbs10=1; // PE4
#define BEEP_OFF      _pbs11=0;_pbs10=0;

#define Relay_Pull()    _pa5=1;_pe1=1;
#define Relay_Zero()    _pa5=0;_pe1=0

#define BACKLIGHT_LEDS_OFF()    
#define BACKLIGHT_LEDS_ON()    

#define CONTROL_LEDS_OFF()   
#define CONTROL_LEDS_ON()    

#define POWER_ICON_OFF()    
#define POWER_ICON_ON()    
#define POWER_ICON_TOGGLE() 

#ifdef FAN_SWAP_ACTIVE
#define FAN1_PIN      _pe6
#define FAN2_PIN      _pa1
#else
#define FAN1_PIN      _pa1
#define FAN2_PIN      _pe6
#endif

#define FAN3_PIN      _pe2

#define FAN1_RUN()    FAN1_PIN=1
#define FAN1_OFF()    FAN1_PIN=0
#define FAN2_RUN()    FAN2_PIN=1
#define FAN2_OFF()    FAN2_PIN=0
#define FAN3_RUN()    FAN3_PIN=1
#define FAN3_OFF()    FAN3_PIN=0

#define KEY_BEEP_MS   		200
#define START_BEEP_MS   	500
#define ALARM_BEEP_MS   	100
#define FAIL_BEEP_MS		2000
#define DEFAULT_TIME_VALUE 	10

#define FULL_SEGMENT_TEST_DELAY         _SEC(1)
#define ZONE_STATE_PROCCES_TIMEOUT	_MSEC(100)
#define UART_PROCCES_TIMEOUT		_MSEC(200)
#define SECOND_PROCCES_TIMEOUT		_SEC(1)
#define SYSTEM_OFF_TIMEOUT  		_MIN(1)
#define ALARM_BEEP_TIMEOUT 		_SEC(30)
#define BOOST_TIMEOUT   		_MIN(5)
#define MENU_TIMEOUT    		_SEC(5)
#define ZONE_COMMUNICATIN_TIMEOUT 	_SEC(30)
#define PAN_TIMEOUT 			_SEC(5)
#define PAN_EXIT_TIMEOUT  		_SEC(55)
#define DISPLAY_FLIP_TIMEOUT  		_MSEC(500)
#define KEY_LONG_PRESS_TIMEOUT 		_MSEC(1500)
#define KEY_LOCK_DISPLAY_TIMEOUT 	_SEC(1)
#define MULTI_KEY_PRESS_TIMEOUT         _SEC(10)
#define ALARM_TONE_TIMEOUT 		_MSEC(200)
#define VERSION_SHOW_TIMEOUT 		_SEC(1)
#define FAST_KEY_TIMEOUT		_MSEC(500)
#define POWER_LIMIT_PROCCES_TIMEOUT     _MSEC(500)
#define TIME_DISPLAY_PROCCES_TIMEOUT    _MSEC(200)
#define POWER_REDUCTION_TIMEOUT 	_MIN(10)
#define IRDA_PROCCES_TIMEOUT		_SEC(1)
#define SYSTEM_SAFETY_TIMEOUT		_MIN(90)
#define BRIDGE_ACTIVATE_TIMEOUT		_SEC(1)
#define KEY_POWER_ICON_CHANGE_TIMEOUT   _SEC(5)
#define KEY_SEARCH_TIMEOUT              _MSEC(100)

#define BAR_SLEEP_TIMEOUT       45 // 45 sec
#define ALARM_REPEAT_VALUE	30

#define KEY_WARM_B     2
#define KEY_SB0        3
#define KEY_SB1        4
#define KEY_SB3        7
#define KEY_SB5        8
#define KEY_SB7        9
#define KEY_SB9        10
#define KEY_SBA        11
#define KEY_LOCK       12
#define KEY_ON_OFF     14
#define KEY_PAUSE      15
#define KEY_WARM_C     16
#define KEY_SC0        17
#define KEY_SC1        18
#define KEY_SC3        19
#define KEY_SC5        20
#define KEY_SC7        23
#define KEY_SC9        24
#define KEY_SCA        26
#define KEY_DEC        27
#define KEY_INC        28
#define KEY_TIMER      29
#define KEY_BRIDGEA    32
#define KEY_SAA        33
#define KEY_SA9        34
#define KEY_SA7        35
#define KEY_SA5        36
#define KEY_SA3        37
#define KEY_SA1        38
#define KEY_SA0        39
#define KEY_WARM_A     40
#define KEY_BRIDGED    41
#define KEY_SDA        42
#define KEY_SD9        43
#define KEY_SD7        44
#define KEY_SD5        45
#define KEY_SD3        46
#define KEY_SD1        47
#define KEY_SD0        48
#define KEY_WARM_D     49

#define KEY_SA2        50
#define KEY_SA4        51
#define KEY_SA6        52
#define KEY_SA8        53

#define KEY_SB2        54
#define KEY_SB4        55
#define KEY_SB6        56
#define KEY_SB8        57

#define KEY_SC2        58
#define KEY_SC4        59
#define KEY_SC6        60
#define KEY_SC8        61

#define KEY_SD2        62
#define KEY_SD4        63
#define KEY_SD6        64
#define KEY_SD8        65
#define KEY_FAIL       66
#define KEY_VERSION    67

#define KEY_BRIDGEE    70
#define KEY_SEA        71
#define KEY_SE9        72
#define KEY_SE7        73
#define KEY_SE5        74
#define KEY_SE3        75
#define KEY_SE1        76
#define KEY_SE0        77
#define KEY_WARM_E     78

#define KEY_SE2        79
#define KEY_SE4        80
#define KEY_SE6        81
#define KEY_SE8        82

#define KEY_IGNORE     0

#define disableinterrupt() 	_emi=0
#define enableinterrupt() 	_emi=1

#define case_group(x)  \
        case ZONE1_##x:\
        case ZONE2_##x:\
        case ZONE3_##x:\
        case ZONE4_##x:\
        case ZONE5_##x

#define timer_group(x)  \
        ZONE1_##x,\
        ZONE2_##x,\
        ZONE3_##x,\
        ZONE4_##x,\
        ZONE5_##x
