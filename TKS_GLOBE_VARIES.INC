;;******************************************
;;****TKS GLOBE VARIES DEFINE FOR ASM CODE *
;;******************************************
IFNDEF  _TKS_Globe_Varies_Inc
#define _TKS_Globe_Varies_Inc

;-DEFINE LIBRARY VERSION
#define _V413_

;-DEFINE C COMPILER VERSION
#define _CCV3_

;-SELECT IC BODY & INCLUDE REFERENCE FILE           
;       _BS86D20A_
;       _BS66F360_          
#define _BS66F360_

#define CPU_IS_BS86D20A          0

#define CPU_IS_BS66F360          1


;-INCLUDE SYSTEM REFERENCE FILE                     
;       BS86D20A-3.INC      
;       BS66F360.INC
IF      CPU_IS_BS86D20A==1

Include BS86D20A-3.INC

endif


IF      CPU_IS_BS66F360==1

INCLUDE BS66F360.INC

ENDIF

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;------------------------
;-DEFINE SYSTEM CLOCK   -
;------------------------
#define SystemClock             2       ;0=8MHZ
                                        ;1=12MHZ
                                        ;2=16MHZ


;--------------------------------
;-TOUCH KEY LIBRARY VARIES DEFINE
;--------------------------------
;-numeric operate ; range 0 ~ 15;
#define DebounceTimes           2       ;0=40ms; 7=110ms    ref(5~7)

;-numeric operate ; range 0 ~ 15; function: Time period to calibrate ref(4~8)
#define AutoCalibrationPeriod   9       ;auto calibration period select 0=80ms .....15=1280ms

;-bit operate                   ; function: Sensitive double up
#define HighSensitive           0       ;0=Normal ; 1=High Sensitive

;-numeric operate ; range 0 ~ 15; function: key holding time ,if time out will reset key status to non-press
#define MaximumKeyHoldTime      9       ;0=disable  ; 1=4 secend ...... 15=60secend

;-bit operate ; range 0/1       ; function: Fasting internal singal filter speed led key response faster
#define FastResponse            1       ;0=Normal   ; 1=Fast Response

;-bit operate ; range 0/1       ; function: enalbe hardware hopping function
#define AutoFrequencyHopping    1       ;0=disable  ; 1=enable

;-bit operate ; range 0/1       ; function: only one or all key active at the same time
#define OneKeyActive            0       ;0=all key  ; 1=one key {active}

;-bit operate ; range 0/1       ; function: Low power consumption
#define PowerSave               0       ;0=disable  ; 1=power save mode

;-bit operate ; range 0/1       ; function: Noise interfere protect to prevent false trigger
#define NoiseProtect            1       ;0=disable  ; 1=enable

;-bit operate ; range 0/1       ; function: moving calibration signal whatever key press or not
#define MovingCalibration       1       ;0=calibrate when key non press
                                        ;1=enable calibration whatever key press or not



;-Key threshold define
#define Key1Threshold           13     ;suggestion range 10 ~ 64  10~40
#define Key2Threshold           13
#define Key3Threshold           13
#define Key4Threshold           13
;--
#define Key5Threshold           13
#define Key6Threshold           13
#define Key7Threshold           13
#define Key8Threshold           13
;--
#define Key9Threshold           13
#define Key10Threshold          13
#define Key11Threshold          13
#define Key12Threshold          13
;--
#define Key13Threshold          13
#define Key14Threshold          13
#define Key15Threshold          13
#define Key16Threshold          13
;--
#define Key17Threshold          13
#define Key18Threshold          13
#define Key19Threshold          13
#define Key20Threshold          13
;--
#define Key21Threshold          13
#define Key22Threshold          13
#define Key23Threshold          13
#define Key24Threshold          13
;--
#define Key25Threshold          13
#define Key26Threshold          13
#define Key27Threshold          13
#define Key28Threshold          13



;---------------------------------
;-DEFINE PIN AS I/O OR TOUCH INPUT
;---------------------------------
;                               :.3.:.:.:.:.2.:.:.:.:.1.:.:.:.:.B   ;0=IO
#define IO_TOUCH_ATTR           00001110110011111110111111001110B   ;1=TOUCH INPUT
;                               21^987654321^987654321^987654321B   ;KEY32~KEY1


;-----------------------------------------
;-conbine above varies in GlobeOptionA/B/C
;-----------------------------------------
#define GlobeOptionA            (AutoCalibrationPeriod<<4)|DebounceTimes
#define GlobeOptionB            (MaximumKeyHoldTime<<4)|HighSensitive
#define GlobeOptionC            (MovingCalibration<<7)|(PowerSave<<6)|(OneKeyActive<<5)|(NoiseProtect<<4)|(AutoFrequencyHopping<<3)|(FastResponse<<2)

ENDIF
;//*/

