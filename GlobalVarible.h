/*
 * DriverPara.h
 *
 *  Created on: 2020年8月20日
 *      Author:
 */
//***************************************************************************
//版权所有（C）All rights reserved.
//***************************************************************************
//   文件名: GlobalVarible.h

// 文件版本: 1.0

// 文件描述: 本文包含全局变量及结构体

//***************************************************************************


#ifndef GLOBALVARIBLE_H_
#define GLOBALVARIBLE_H_

#include "Platform_Types.h"
#include "ACR.h"
#include "ASR.h"
#include "SVPWM.h"
#include "DriverPara.h"
#include "MotorPara.h"
#include "ADC.h"
#include "CoordTrans.h"
#include "SMO.h"
#include "Filter.h"
#include <StateMachine.h>
#include "CalcRamp.h"
#include "Resolver.h"

//控制相关设置
#define CURRLOOPCNT   (20)   // 电流环运行次数(次)（运行完后执行速度环）
#define SMPTIM        (128)  // 电流零点采样次数(次)
#define ISOFFSET      (2048) // 电流初始采样判断参考值

#define CUTSPEED      (1500)  // 有感切换无感速度点(rpm)

#define CUT_KEEPTIME  (200)  // 有感切换无感速度点保持时间
                             // 具体保持时间计算公式为：
                             // CUT_KEEPTIME * PWM频率/(CURRLOOPCNT*1000) (ms)
#define LOC_VOLTAGE   (1200)  // 初始定位电压(Q14标幺值)需根据实际电压计算

#define MATH_PI_OVER_TWO_IQ  (16384)//对应90°

#define  RESOLVER_SAMPLE_H  GpioDataRegs.GPASET.bit.GPIO16 = 1
#define  RESOLVER_SAMPLE_L  GpioDataRegs.GPACLEAR.bit.GPIO16 = 1
#define  RESOLVER_RES_H     GpioDataRegs.GPASET.bit.GPIO17 = 1
#define  RESOLVER_RES_L     GpioDataRegs.GPACLEAR.bit.GPIO17 = 1
#define  RESOLVER_A0_H      GpioDataRegs.GPASET.bit.GPIO18 = 1
#define  RESOLVER_A0_L      GpioDataRegs.GPACLEAR.bit.GPIO18 = 1
#define  RESOLVER_A1_H      GpioDataRegs.GPASET.bit.GPIO19 = 1
#define  RESOLVER_A1_L      GpioDataRegs.GPACLEAR.bit.GPIO19 = 1
#define  RESOLVER_WR_H      GpioDataRegs.GPASET.bit.GPIO23 = 1
#define  RESOLVER_WR_L      GpioDataRegs.GPACLEAR.bit.GPIO23 = 1

#define AD2S1210_REG_CONTROL  0x92
#define AD2S1210_REG_EXFC     0x91
#define AD2S1210_REG_POS_H    0x80
#define AD2S1210_REG_POS_L    0x81

#define  TEST_DISABLE GpioDataRegs.GPACLEAR.bit.GPIO7 = 1//失能
#define  TEST_ENABLE  GpioDataRegs.GPASET.bit.GPIO7 = 1//使能

// 状态机测试转换 条件变量
typedef struct STATEMACHINE_TEST_DEF {
    sint16   FaultState;
    sint16   LowVolt28;
    sint16   HighVolt270;
    boolean  SelfCheckCmd;
    boolean  CheckFinish;

    boolean  CheckFault;
    boolean  StartCmd;
    boolean  InitDown;   // 默认值：0
    sint16   MotorSpeed;
    sint16   BootLoader;
    sint16   On;
    sint16   Off;
}STATEMACHINE_TEST;

#define STATEMACHINE_TEST_DEFULT { \
        0,28,270,0,0,\
        0,0,0,0,0,0,0\
                                  }
// 全局变量标志位，用于状态机调用应用层不同程序
typedef struct GLOBALFLAG_STRUCT_DEF{

    boolean b_PWMEn:1;              /*  PWM输出使能标志位
                                      Init、Standby、Ready、BootLoader、ShutDown、Fault状态下为0;
                                      Run状态下为1, ParamCheck 状态下为1;
                                      Run-Ready：切换过程中清0; ParamCheck-Ready：切换过程中清0        */

    boolean b_PWMDisEn:1;           /*  PWM输出失能标志位
                                                                                                                        默认值：1 代表在Init状态中就使能*/

    boolean b_InitParamEn:1;        /*  ACRPI、ASRPI、滤波、全局变量参数初始化使能标志位
                                                                                                                         默认值：1 代表在Init状态中就使能  Init-Standby 切换过程清0         */


    boolean b_InitADCSampValEn:1;     /*  ADC采样值初始化使能标志位
                                      Init状态进入后置1; Init-Standby 切换过程清0                    */

    boolean b_DataCommEn:1;           /*  启动数据通信使能标志位
                                      Standby状态进入后置1; ShutDown状态持续300ms后 切换过程清0          */

    boolean b_CalcHVBusSampEn:1;      /*  高压母线电压采样计算使能标志位
                                      Standby状态进入后置1; ShutDown状态清0                          */

    boolean b_CalcLVBusSampEn:1;      /*  低压母线电压采样计算使能标志位
                                      Standby状态进入后置1; ShutDown状态清0                          */

    boolean b_CalcMTTemptSampEn:1;    /*  电机温度采样计算使能标志位
                                      Standby状态进入后置1; ShutDown状态清0                          */

    boolean b_CalcDRVTemptSampEn:1;   /*  驱动器温度采样计算使能标志位
                                      Standby状态进入后置1; ShutDown状态清0                          */

    boolean b_DiagASWFaultEn:1;       /*  应用层故障检测使能标志位
                                      Standby状态进入后置1; ShutDown状态清0                          */

    boolean b_ClrParamEn:1;           /*  ACRPI、ASRPI、速度队列参数值清除使能标志位
                                      Standby状态进入后置1; Standby-Run 切换过程清0                  */

    boolean b_DiagFOCFaultEn:1;       /*  FOC故障检测使能标志位
                                      Run状态进入后置1; Run-Ready 切换过程清0                        */

    boolean b_ThetaLocationEn:1;     /*   Theta初始角度定位
                                                                                              */

    boolean b_RunFOC:1;               /*  FOC使能标志位
                                      Run状态进入后置1; Run-Ready 切换过程清0                           */

    boolean b_CheckMTParamEn:1;       /*  电机参数检测使能标志位
                                      ParamCheck状态进入后置1                                       */

} GLOBALFLAG_STRUCT;

#define GLOBALFLAG_STRUCT_DEFULT {  \
    0,1,0,0,0,\
    0,0,0,0,0,\
    0,0,0,0,0,\
}

////////时间片时间基准结构体/////////
typedef struct OMS_TIMER_STRUCT_DEF{

    boolean Oms100us_int_flag:1;
    boolean Oms1ms_int_flag:1;
    boolean Oms100ms_int_flag:1;

    uint16 Oms1ms_cnt;
    uint16 Oms100ms_cnt;

} OMS_TIMER_STRUCT;

#define OMS_TIMER_STRUCT_DEFULT {  \
    0,0,0,0,0,\
}

/***********************************************************
*                 全局变量声明                                                         *
***********************************************************/
extern uint16 run_stop_cnt ;
extern uint16 iac_stop_HF ;
extern uint16 SamZeroFin ;
////
extern sint16 udc0 ;
extern uint16 Udc_cnt ;
extern sint32 Udc_sum ;
extern sint16 Udc_up ;

extern sint16 Idc0 ;
extern uint16 Idc_cnt ;
extern sint32 Idc_sum ;
extern sint16 Idc_up ;
////应用于整个程序中的全局变量
extern sint16 Vdc_Over_Sqrt_Three ;
extern sint16 Vdc_Over_Sqrt_ThreeLim ;
extern sint16 FOCtoSMO_Theta_Switch ;

extern sint32 g_AngleMax ;  //电流环误差积分上限值（IQ13）
extern sint32 g_AngleMin ;  //电流环误差积分下限值（IQ13）

extern uint16 errors1 ;
extern uint16 errors2 ;
extern uint16 RS422_FLAG ;
extern uint16 RS422_cnt ;
extern uint16 erRcv_B ;
extern uint16 Model_B ;
extern uint16 Motor_Number_B ;
extern uint16 command_B ;
extern sint16 SpeedRef_Temp ;
extern uint16 Model ;
extern uint16 Motor_Number ;
extern uint16 command ;

extern uint16 run_stop_flag ;
extern uint16 run_JE_flag ;
extern uint16 temp_control_up;
extern uint16 IB2_3;

extern int16 Udc_a;///预设500Hz
////RS422.c使用到的全局变量
extern uint16 FrameError ;
extern uint16 FrameError2 ;
extern uint16 SendArray[35];

extern uint16 SendBuffer[31];
extern sint16 length ;
extern uint16 times ;


extern uint16 AFlag ;
extern uint16 Flash_Flag ;

///SVPWM
extern SvpwmStr  SVPWM;  //SVPWM使用的结构体

extern ACR_PI_STRUCT      AcrPI_D ;
extern ACR_PI_STRUCT      AcrPI_Q ;
extern ASR_PI_STRUCT      AsrPI   ;
extern WD_PI_STRUCT       PID_fw ;
extern Slope_Typedef      Speed_Ramp;

extern ADCSAMPLE_STRUCT   AdcSampVal;
extern COORDTRANS_STRUCT  Is ;
extern COORDTRANS_STRUCT  Us ;
extern SMO_STRUCT         SMO ;
extern PLL_STRUCT         PLL ;

extern sint16 g_PWMCtrPeriod ;   //PWM计数器周期值
extern sint16 g_ACRCNT ;     // 电流环运算次数
extern sint16 Angle_VF ;    //VF中给定角度 -32768 to 32767 为-pi to pi
extern sint16 Angle_Step ;  //VF中每次角度变化量

extern sint16 AngleAdd_test ;
extern sint16 IFtoSMO_Switch ;
extern sint16 g_AngleDiff ;
//extern sint16 g_AngleDiff_Step ;    //自动补偿角度变化值

extern sint16 g_Udref_Max ;    //ACR_D输出比较值上限 100
extern sint16 g_Udref_Min ;    //ACR_D输出比较值下限 100
extern sint16 g_SpeedSlope_open ;  //转速变化斜率 每秒变化 rpm/s
extern sint16 g_SpeedSlope_close ;  //转速变化斜率 每秒变化 rpm/s
extern sint16 g_SpeedSlope_close_down;  //转速变化斜率 每秒变化 rpm/s

extern sint16 iau0 ;
extern sint16 ibu0 ;
extern sint16 icu0 ;
extern sint16 ia_up ;
extern sint16 ib_up ;
extern sint16 ic_up ;



//标识
extern uint16 motor_flag ;
extern GLOBALFLAG_STRUCT GlobleFlag ;
extern STATEMACHINE_TEST StateTest ;
extern driveStates_t  g_cntrState;
extern RESOLVER_STRUCT  Rslvr;
///
extern uint16 IF_CURRENT ;
extern sint16 g_AcrKp ;       //特别注意Kp为IQ10  范围-32 t0 +32
extern sint16 g_AcrKi ;       //特别注意Ki为IQ13  范围-4 to +4

extern sint16 g_WDKp ;
extern sint16 g_WDKi ;

extern sint16 g_SMO_F ;
extern sint16 g_SMO_G ;
extern sint16 g_SMO_Ksw ;

extern sint16 g_PllKp ;       //特别注意Kp为IQ10  范围-32 t0 +32
extern sint16 g_PllKi ;       //特别注意Ki为IQ13  范围-4 to +4

extern sint16 g_AsrKp_Sensorless;  //无感kp，特别注意Kp为IQ13  范围-4 t0 +4
extern sint16 g_AsrKi_Sensorless;  //无感ki，特别注意Ki为IQ13  范围-4 to +4

extern const DriverPara  *pDRVParam;      // 驱动器参数
                                  // 在DriverPara.h中定义

extern const MotorPara   *pMTParam;       // 电机参数
                                  // 在MotorPara.h中定义

extern OMS_TIMER_STRUCT Oms_Timer_Swich ;


#endif /* GLOBALVARIBLE_H_ */
