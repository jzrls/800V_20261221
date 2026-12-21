/*
 * GlobalVarible.c
 *
 *  Created on: 2020年8月20日
 *      Author:
 */
#include "GlobalVarible.h"

/***********************************************************
*                 全局变量定义                                                         *
***********************************************************/
//故障标识处理
uint16 run_stop_cnt = 0;
uint16 iac_stop_HF = 0;

///模拟量处理
uint16 SamZeroFin = 0;

sint16 udc0 = 0;
uint16 Udc_cnt = 0;
sint32 Udc_sum = 0;
sint16 Udc_up = 0;

sint16 Idc0 = 0;
uint16 Idc_cnt = 0;
sint32 Idc_sum = 0;
sint16 Idc_up = 0;

////应用于整个程序中的全局变量
sint16 Vdc_Over_Sqrt_Three = 0;
sint16 Vdc_Over_Sqrt_ThreeLim = 0;
sint16 FOCtoSMO_Theta_Switch = 0;

sint32 g_AngleMax = 0;  //电流环误差积分上限值（IQ13）
sint32 g_AngleMin = 0;  //电流环误差积分下限值（IQ13）

uint16 errors1 = 0;
uint16 errors2 = 0;
uint16 RS422_FLAG = 0;
uint16 RS422_cnt = 0;
uint16 erRcv_B = 0;
uint16 Model_B = 0;
uint16 Motor_Number_B = 0;
uint16 command_B = 0;
sint16 SpeedRef_Temp = 0;
uint16 Model = 0;
uint16 Motor_Number = 0;
uint16 command = 0;

uint16 run_stop_flag = 0;
uint16 run_JE_flag = 0;
uint16 temp_control_up = 0;
uint16 IB2_3 = 0;

int16 Udc_a = 8784;///预设500Hz

////RS422.c使用到的全局变量
uint16 FrameError = 0;
uint16 FrameError2 = 0;
uint16 SendArray[35] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};

////SCI.c使用到的全局变量
uint16 SendBuffer[31];
sint16 length = 0;
uint16 times = 0;


uint16 AFlag = 0;
uint16 Flash_Flag = 0;

///SVPWM
SvpwmStr  SVPWM;  //SVPWM使用的结构体

ACR_PI_STRUCT      AcrPI_D = ACRPI_CONST_DEFAULTS;
ACR_PI_STRUCT      AcrPI_Q = ACRPI_CONST_DEFAULTS;
ASR_PI_STRUCT      AsrPI   = ASRPI_CONST_DEFAULTS;
WD_PI_STRUCT      PID_fw = WDPI_CONST_DEFAULTS;
Slope_Typedef      Speed_Ramp;

ADCSAMPLE_STRUCT   AdcSampVal;
COORDTRANS_STRUCT  Is = COORDTRANS_STRUCT_DEFAULTS;
COORDTRANS_STRUCT  Us = COORDTRANS_STRUCT_DEFAULTS;
SMO_STRUCT         SMO = SMO_CONST_DEFAULTS;
PLL_STRUCT         PLL = PLL_CONST_DEFAULTS;

sint16 g_PWMCtrPeriod = 0;   //PWM计数器周期值
sint16 g_ACRCNT = 0;     // 电流环运算次数
sint16 Angle_VF = 0;    //VF中给定角度 -32768 to 32767 为-pi to pi
sint16 Angle_Step = 0;  //VF中每次角度变化量

sint16 AngleAdd_test = 0;
sint16 IFtoSMO_Switch = 0;
sint16 g_AngleDiff = 0;
//sint16 g_AngleDiff_Step = 100;    //自动补偿角度变化值

sint16 g_Udref_Max = 100;    //ACR_D输出比较值上限 100
sint16 g_Udref_Min = -100;    //ACR_D输出比较值下限 100
sint16 g_SpeedSlope_open = 0;  //转速变化斜率 每秒变化 rpm/s
sint16 g_SpeedSlope_close = 0;  //转速变化斜率 每秒变化 rpm/s
sint16 g_SpeedSlope_close_down = 0;  //转速变化斜率 每秒变化 rpm/s

sint16 iau0 = 0;
sint16 ibu0 = 0;
sint16 icu0 = 0;
sint16 ia_up = 0;
sint16 ib_up = 0;
sint16 ic_up = 0;


////标识
uint16 motor_flag = 0;
GLOBALFLAG_STRUCT GlobleFlag = GLOBALFLAG_STRUCT_DEFULT;
STATEMACHINE_TEST StateTest = STATEMACHINE_TEST_DEFULT;
driveStates_t  g_cntrState;
RESOLVER_STRUCT  Rslvr = RESOLVER_DEFAULTS;

///参数
uint16 IF_CURRENT = 0;
sint16 g_AcrKp = 0;       //特别注意Kp为IQ10  范围-32 t0 +32
sint16 g_AcrKi = 0;       //特别注意Ki为IQ13  范围-4 to +4

sint16 g_WDKp = 0;
sint16 g_WDKi = 0;

sint16 g_SMO_F = 0;
sint16 g_SMO_G = 0;
sint16 g_SMO_Ksw = 0;

sint16 g_PllKp = 0;       //特别注意Kp为IQ10  范围-32 t0 +32
sint16 g_PllKi = 0;       //特别注意Ki为IQ13  范围-4 to +4

sint16 g_AsrKp_Sensorless;  //无感kp，特别注意Kp为IQ13  范围-4 t0 +4
sint16 g_AsrKi_Sensorless;  //无感ki，特别注意Ki为IQ13  范围-4 to +4

const DriverPara  *pDRVParam;      // 驱动器参数
                                  // 在DriverPara.h中定义

const MotorPara   *pMTParam;       // 电机参数
                                  // 在MotorPara.h中定义

OMS_TIMER_STRUCT Oms_Timer_Swich = OMS_TIMER_STRUCT_DEFULT;



