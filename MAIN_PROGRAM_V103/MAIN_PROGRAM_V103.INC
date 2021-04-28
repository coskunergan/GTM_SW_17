; ========================================================================================================================
; * Created by: Holtek Touch Key Workshop, Version 3.0.2.6
; MAIN_PROGRAM_V101.inc
; 05:48:27 PM Friday, October 24, 2014
; =========================================================================================================;;***********************************
;;***** MAIN_PROGRAM INCLUDE FILE   *
;;***********************************
;=-------------------------------
;=INCLUDE LIBRARY               -
;=EXTERNAL REFERENCE FILE       -
;=-------------------------------

#define PowerSave               0

#define SystemClock             2       ;0=8MHZ
                                        ;1=12MHZ
                                        ;2=16MHZ
                                        
#define _BS66F360_

INCLUDE BS66F360.INC

INCLUDE "MAIN_PROGRAM_20160302.MCU"

;--
INCLUDE "..\USER_PROGRAM\USER_PROGRAM.AEX"
#DEFINE EXTEND_FUNCTION_1A_INITIAL      _USER_PROGRAM_INITIAL
#DEFINE EXTEND_FUNCTION_1A              _USER_PROGRAM
