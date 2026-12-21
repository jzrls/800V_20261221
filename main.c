

/**
 * main.c
 */
#include "DSP2833x_Device.h"     // DSP2833x 头文件
#include "DSP2833x_Examples.h"
#include <Platform_Types.h>
#include <Interrupt.h>
#include <PWM.h>
#include "Flash2833x_API_Library.h"
#include "SCI.h"
#include "McBsp.h"
#include "Resolver.h"
#include "CalcCurrent.h"
#include "IQmath.h"
#include "Math_func.h"
//#include "IQmathLib.h"

#define  DRIVER_POWER_DISABLE GpioDataRegs.GPACLEAR.bit.GPIO6 = 1//失能
#define  DRIVER_POWER_ENABLE  GpioDataRegs.GPASET.bit.GPIO6 = 1//使能

#define  DRIVER_RES_DISABLE GpioDataRegs.GPBCLEAR.bit.GPIO39 = 1//失能
#define  DRIVER_RES_ENABLE  GpioDataRegs.GPBSET.bit.GPIO39 = 1//使能

#define SPD_FAULT_SET GpioDataRegs.GPACLEAR.bit.GPIO26 = 1
#define SPD_FAULT_CLR GpioDataRegs.GPASET.bit.GPIO26 = 1


void Flash_Write_Flag(void);
void EnableDog(void);
interrupt void MainISR(void);
void run_alarm_2(void);
void Run_speed(void);
void speed_set(void);
void run_selfstop(void);
void Init_HW_Fault(void);
void Read_adc(void);

FLASH_ST EraseStatus;
boolean AdcInitDiag;

uint16 PowerOnInitCnt = 0;
uint16 PowerOnInitDone = 0;
uint16 DogEnFirst = 0;
uint16 DogHoldEn = 1;

uint16 CycleSelfCheckEn = 0;
uint16 CycleSelfCheckCnt = 0;
uint16 temp_C_flag = 0;
uint16 in_1 = 0,in_2 = 0,in_3 = 0,in_4 = 0;
sint16 Is_Lim = 3145;

sint32 ACPower_Temp = 0;
sint32 ACPower = 0;
sint32 ACPowerLim = 0;
sint16 idc_flag_stop = 0;

uint16 idc_stop_HF = 0;
uint16 temp_stop_HF = 0;      //电机过温停机恢复
uint16 V28_ST = 0;
uint16 udc_flag1 = 0;
uint16 udc_flag4 = 0;
uint16 udc_stop_HF = 0;
uint16 POWER_LIM_FLAG = 0;//限功率运行标志

sint16 testIN01 = 468;
//sint32 testOUT = 0;
sint16 test001 = 0;
uint16 test002 = 0;
uint16 test003 = 0;
uint16 test004 = 0;
uint16 Speedtest = 0;
extern Uint16 IQmath_LoadStart;
extern Uint16 IQmath_LoadEnd;
extern Uint16 IQmath_RunStart;
extern uint32 g_k_RIbase_Smp2PU;

//extern Uint16 cinit_LoadStart;
//extern Uint16 cinit_LoadEnd;
//extern Uint16 cinit_RunStart;
//
//extern Uint16 econst_LoadStart;
//extern Uint16 econst_LoadEnd;
//extern Uint16 econst_RunStart;

sint16 TEST_00001_A = 0;
sint16 TEST_00001_B = 0;
sint32 TEST_00001_C = 0;

sint32 TEST_00002_C = 0;
#define HARD_CONTROL_SIGNAL GpioDataRegs.GPBDAT.bit.GPIO49



#pragma CODE_SECTION(MainISR, "ramfuncs");

int main(void)
{

    InitSysCtrl();
    //
    // Initialize the PIE control registers to their default state.
    MemCopy(&RamfuncsLoadStart,&RamfuncsLoadEnd,&RamfuncsRunStart);
    MemCopy(&Flash28_API_LoadStart,&Flash28_API_LoadEnd,&Flash28_API_RunStart);
    MemCopy(&IQmath_LoadStart,&IQmath_LoadEnd,&IQmath_RunStart);
//    MemCopy(&cinit_LoadStart,&cinit_LoadEnd,&cinit_RunStart);
//    MemCopy(&econst_LoadStart,&econst_LoadEnd,&econst_RunStart);
    InitFlash();

    InitPieCtrl();
    // Initialize the PIE vector table with pointers to the shell Interrupt
    InitPieVectTable();

    EALLOW;
    Flash_CPUScaleFactor = SCALE_FACTOR;
    Flash_CallbackPtr = 0;                //关闭FLASH回调函数
    EDIS;

    InitGpio();
    //GpioDataRegs.GPACLEAR.bit.GPIO6 = 1;//失能
    SPD_FAULT_CLR;
    DRIVER_POWER_DISABLE;
    DRIVER_RES_ENABLE;
  //  TEST_DISABLE;

    //TBCLK=SYSCLKOUT/4
    Initpwm(500,100);
    //
    Init_HW_Fault();
    DisablePWM();
    //
    InitADC3();
    //
    InitSCIB();

    McBSP_SPI_Master_Init();

    InitRslvr();

    Assign_ISR();

    Defult_State();

    Flash_Flag = 0;

    EALLOW;
    SysCtrlRegs.PCLKCR0.bit.TBCLKSYNC = 1;   // Enable TBCLK within the ePWM
    EDIS;

    while(1)
    {
        if(Flash_Flag == 0xAA55)            //仅执行一次，不允许在看门狗复位周期到之前，多次写FLASHB，
        {
               DisablePWM();                 //关闭PWM模块输出
               GpioDataRegs.GPACLEAR.bit.GPIO6 = 1;//失能
               if(AFlag == 0)
               {
                    AFlag = 1;
                    //写入后，读取，若不成功，则连续操作3次
                    Flash_Write_Flag();
               }
        }
        //// 看门狗使能
        if((DogEnFirst == 0) && (PowerOnInitDone == 1))
        {
            DogEnFirst = 1;
            EALLOW;
            SysCtrlRegs.WDCR = 0x002F;
            EDIS;
        }

        //////时间片轮询
        //////1ms
        if(Oms_Timer_Swich.Oms1ms_int_flag == 1)
        {
            Oms_Timer_Swich.Oms1ms_int_flag = 0;

            if(DogHoldEn == 1)
            {
                KickDog();
            }

            if (CycleSelfCheckEn)
            {
                Read_adc();
            }

            if(PowerOnInitDone == 1)
            {
              DRIVER_RES_DISABLE;
              StateTable[g_cntrState.event][g_cntrState.state]();
              run_alarm_2();
            }
            //上电8s计数
            if(RS422_cnt < 8000)
            {
                RS422_cnt++;
            }
            else
            {
                RS422_cnt = 8000;
                RS422_FLAG = 1;
            }

            // 判断PWM何时使能，配合状态机修改
                if(1 == GlobleFlag.b_PWMDisEn)
                {
                    DisablePWM();                 //关闭PWM模块输出
                    GlobleFlag.b_PWMDisEn = 0;    //完成相应的操作后将事件标志位清零,LYF,ZXY,XDX
                }

                if (1 == GlobleFlag.b_PWMEn)
                {
                    //使能前先复位默认占空比50%,LYF,ZXY,XDX
                    UpdatePWM_Duty(469, 469, 469);
                    EnablePWM();             //使能PWM模块输出
                    GlobleFlag.b_PWMEn = 0;
                }

            // Init状态进行初始化
            if(TRUE == GlobleFlag.b_InitParamEn)                             //检测ACR初始化标志位
            {
                /*ACR参数初始化*/
                InitACR_Param_D(&AcrPI_D);                                     //初始化ACR参数
                InitACR_Param_Q(&AcrPI_Q);
                InitWD_Param(&PID_fw);

                /*ASR参数初始化*/
                InitASR_Param(&AsrPI);
                InitSlewPerSeconds(&Speed_Ramp, 1000);
                g_SpeedSlope_open = 500;           //速度斜坡
                /*滤波器参数初始化*/
              //  g_Filter_a = 1147;    //0.07,IQ14
             //   InitRC16Filter(&Speed_Filter, g_Filter_a);

                /////一阶低通滤波初始化
                Udc_a = CalcFilterCoef(100,10000); //计算速度滤波器参数（IQ15）

                InitSMO_Param(&SMO);
                InitPLL_Param(&PLL);

        //        ResetSpeedCalc(pMTParam->RV_PolePairs);                      // 初始化速度队列
                GlobleFlag.b_InitParamEn = 0;                                //清除ACR初始化标志位

            }
            // 在Ready状态中清理PI参数
            if(TRUE == GlobleFlag.b_ClrParamEn)
            {
                ClearACR_Param(&AcrPI_D);//清除ACR积分项
                ClearACR_Param(&AcrPI_Q);
                ClearWD_Param(&PID_fw);
                ClearASR_Param(&AsrPI);
                ClearPLL_Param(&PLL);
        //        ResetSpeedCalc(pMTParam->RV_PolePairs);

        //        清除上位机收到的数据，测试用
                AsrPI.Speed_Ref = 0;
                IFtoSMO_Switch = 0;
                GlobleFlag.b_ClrParamEn = 0;
       //         POWER_LIM_FLAG = 0;
                Angle_VF = 0;
                Angle_Step = 0;
                POWER_LIM_FLAG = 0; // 当故障停机前处于限功率时，故障停机后启动加速度会变成1000
            }

        }
        //////100ms
        if(Oms_Timer_Swich.Oms100ms_int_flag == 1)
        {
            Oms_Timer_Swich.Oms100ms_int_flag = 0;

            if(1 == GlobleFlag.b_ThetaLocationEn)
            {
                DRIVER_POWER_ENABLE;
                GlobleFlag.b_ThetaLocationEn = 0;
            }

            RS422Work();

        }

    }

//	return 0;
}

///
////
interrupt void MainISR(void)
{
    //TEST_ENABLE;
    PowerOnInitCnt++;
    if(PowerOnInitCnt >= 40000)
    {
        PowerOnInitCnt = 40000;
        PowerOnInitDone = 1;
    }
    CycleSelfCheckCnt++;
    if(CycleSelfCheckCnt>=10000)
    {
        CycleSelfCheckCnt = 10000;
        CycleSelfCheckEn = 1;
    }

    GetADC_IsSampVal(&AdcSampVal);   //ADC读取电流值
    ///相电流保护
    if (((AdcSampVal.IaRead > 3399) || (AdcSampVal.IaRead  < 696)
     || (AdcSampVal.IcRead  > 3399) || (AdcSampVal.IcRead  < 696)))// 25A保护
    {
       run_selfstop();
       errors1 |= 0x0002;       //周期BIT故障位
       errors1 |= 0x0040;       //相电流过流故障位
    }

   // AdcSampVal.VdcMeas = (sint16) ((((sint32) (AdcSampVal.ADC_270vRead)) * g_k_HV_Smp2PU) >> 10);
    AdcSampVal.VdcMeas = 16384;     //原16384
    Vdc_Over_Sqrt_Three = (sint16) (((sint32) AdcSampVal.VdcMeas * 9459) >> 14);
    Vdc_Over_Sqrt_ThreeLim = (sint16) (((sint32) Vdc_Over_Sqrt_Three * 14746)>> 14);

    ////模拟量处理
    udc0 = (sint16)((((sint32)(AdcSampVal.ADC_270vRead)*2400)>>12) -2);
    ////一阶低通滤波
    Udc_up = RCFilter(udc0,Udc_up,Udc_a);

    ///母线电流
    if((AdcSampVal.ImRead > AdcSampVal.ImMeasOffset) && (1 == SamZeroFin))
    {
       Idc0 = (sint16)(((sint32)(AdcSampVal.ImRead - AdcSampVal.ImMeasOffset)*250)>>12);
    }
    else
    {
       Idc0 = 0;
    }
    if(Idc_cnt < 32)
    {
        Idc_cnt++;
        Idc_sum += Idc0;
    }
    else
    {
        Idc_cnt = 0;
        Idc_up = Idc_sum >> 5;
        Idc_sum = 0;
    }

    // 判断是否进行电流零漂处理
    if((TRUE == GlobleFlag.b_InitADCSampValEn)&&
       (FALSE == GlobleFlag.b_PWMEn)&&(PowerOnInitDone == 1))                                  //检测初始化电流采样标志位
    {
        AdcInitDiag = CalcADC_IsInitVal(&AdcSampVal);                  //电流零点检测
    }

    if(TRUE == GlobleFlag.b_RunFOC)                    //检测ACR计算标志位
    {
        test004++;
        StartSensorless();               //无传感器运行函数
       // StartSensorACR();
    }

    //////时间片时间基准
    //////1ms时间基准
    Oms_Timer_Swich.Oms1ms_cnt++;
    if(Oms_Timer_Swich.Oms1ms_cnt>=20)
    {
        Oms_Timer_Swich.Oms1ms_int_flag = 1;
        Oms_Timer_Swich.Oms1ms_cnt = 0;
    }
    //////100ms时间片基准
    Oms_Timer_Swich.Oms100ms_cnt++;
    if(Oms_Timer_Swich.Oms100ms_cnt>=2000)
    {
        Oms_Timer_Swich.Oms100ms_int_flag = 1;
        Oms_Timer_Swich.Oms100ms_cnt = 0;
    }
    //////////////////

    ClcMainISR_ACK();
   // TEST_DISABLE;

}

////

void run_alarm_2(void)  //1ms
{
//串口控制
    if (RS422_FLAG == 1)
    {
        //判断串口故障；
        if (erRcv_B == 1000)
        {
            erRcv_B = 0;
            errors1 |= 0x0008;
        }
        if (erRcv_B < 1000)              //B串口故障
        {
            erRcv_B++;
        }
        if (erRcv_B == 500)
        {
            ScibRegs.SCICTL1.bit.SWRESET = 0;  //重启并重新使能SCI
            InitSCIB();
            ScibRegs.SCICTL1.bit.SWRESET = 1;  //重启并重新使能SCI
        }

    }

        Motor_Number = Motor_Number_B;

        //A串口故障，按B串口接收的数据运行电机、A串口恢复后，切换回A串口；
        static uint16 V28_cnt_O = 0;
        static uint16 V28_cnt_S = 0;
        if(HARD_CONTROL_SIGNAL==1)       //硬线控制
        {
            if(V28_cnt_O<100)
            {
                V28_cnt_O++;
            }else
            {
                V28_cnt_O = 0;
                V28_ST = 1;                         //28V接通有效
            }
        }
        else
        {
            if(V28_cnt_S<100)
            {
                V28_cnt_S++;
            }else
            {
                V28_cnt_S = 0;
                V28_ST = 0;
            }
        }

        if((errors1&0x0008) == 0x0008)
        {
                if(V28_ST == 1)
                {
                    Motor_Number = 13;
                    if((Motor_Number==11)||(Motor_Number==12)||(Motor_Number==13))
                    {
                        Model = 1;
                        command = 0x06; //硬线低档
                    }

                }
                else
                {
                    command = 0;  //停机
                }

        }

//////////////欠速故障//////////////////////////////
        ////欠速故障告警
        static uint16 SSpeedEnCnt = 0;
        if((PLL.PllESpeed_M<2000))
        {
            if(SSpeedEnCnt<7000)
            {
                SSpeedEnCnt++;
            }
            else
            {
                SSpeedEnCnt = 0;
                SPD_FAULT_SET;
            }

        }
        else
        {
            SSpeedEnCnt = 0;
            SPD_FAULT_CLR;
        }

/******************控制器温度保护******************/
    if(temp_control_up > 110)
    {
        if(temp_C_flag<5000)
        {
             temp_C_flag++;
        }else
        {
              temp_C_flag = 0;
              errors1 |= 0x0002; //周期BIT故障
              errors2 |= 0x0008; //过热停机
              run_selfstop();
        }
    }

/******************控制器温度保护******************/

/***********************母线电流保护***********************/
    if(Idc_up>35)  //7A保护
     {
         if(idc_flag_stop<48)
         {
             idc_flag_stop++;
         }else
         {
             idc_flag_stop = 0;
             errors1 |= 0x0002;     //周期BIT故障
             errors1 |= 0x0080;     //母线过流停机
             run_selfstop();
         }
     }else
     {
         idc_flag_stop = 0;
     }
/***********************母线电流保护***********************/

/***********************过压保护***********************/
    if (Udc_up >= 1200)
    {
        if (udc_flag1 < 48)
        {
            udc_flag1++;
        }
        else
        {
            udc_flag1 = 0;
            errors1 |= 0x0002;   //周期BIT故障
            errors2 |= 0x0002;   //过压告警
            errors2 &= 0xFFFE;   //清除欠压停机标识
            run_selfstop();
        }
    }
    else
    {
        udc_flag1 = 0;
    }
/***********************过压保护***********************/

/***********************欠压保护***********************/
    if (Udc_up < 300)
    {
        if (udc_flag4 < 3)
        {
            udc_flag4++;
        }
        else
        {
            udc_flag4 = 0;
            errors1 |= 0x0002; //周期BIT故障
            errors2 |= 0x0001; //欠压告警
            errors2 &= 0xFFFD; //清除过压告警
            run_selfstop();
        }
    }
    else
    {
        udc_flag4 = 0;
    }
/***********************欠压保护***********************/

/***********************失步保护***********************/
//        static sint16 OutStep_Pro_Cnt = 0;
//        in_1 = (((uint32) Is.Alpha * Is.Alpha) >> 13)
//                + (((uint32) Is.Beta * Is.Beta) >> 13);
//        in_2 = (((uint32) in_1 * g_k_RIbase_Smp2PU * 5) >> 13);
//        in_3 = ((uint32) ACPower * 409) >> 10;
//        in_4 = (((uint32) Is_Lim * Is_Lim) >> 13) >> 6;      //IS达到电流限幅的0.125倍启用失步保护
//        if ((in_2 >= in_3) && (TRUE == GlobleFlag.b_RunFOC) && (in_1 >= in_4))
//        {
//            if (OutStep_Pro_Cnt < 10000)
//            {
//                OutStep_Pro_Cnt++;
//            }
//            else
//            {
//                OutStep_Pro_Cnt = 0;
//                errors1 |= 0x0002;      //周期BIT故障
//                errors2 |= 0x0020;      //堵转故障
//                errors2 |= 0x0010;      //失步故障
//                run_selfstop();
//            }
//
//        }
//        else
//        {
//            if (OutStep_Pro_Cnt > 1)
//                OutStep_Pro_Cnt--;
//            else
//                OutStep_Pro_Cnt = 0;
//        }
/***********************失步保护***********************/

/***********************新增US.Q失步保护***********************/
        static sint16 Oms_SB_Stop_Cnt = 0;
        if( (TRUE == GlobleFlag.b_RunFOC)&&(PLL.PllESpeed_M >= 3000)&&(Us.Q < 2000) )
        {
            if (Oms_SB_Stop_Cnt < 10000)
            {
                Oms_SB_Stop_Cnt++;
            }
            else
            {
                Oms_SB_Stop_Cnt = 0;
                errors1 |= 0x0002;      //周期BIT故障
                errors1 |= 0x0020;      //堵转故障
                run_selfstop();
            }
        }
        else
        {
            if (Oms_SB_Stop_Cnt > 1)
                Oms_SB_Stop_Cnt--;
            else
                Oms_SB_Stop_Cnt = 0;
        }
/***********************新增US.Q失步保护***********************/

/***********************新增低速保护***********************/
        static sint16 Oms_DS_Stop_Cnt = 0;
        if( (TRUE == GlobleFlag.b_RunFOC)&&(PLL.PllESpeed_M < 1000)&&( IFtoSMO_Switch == 1 ) )
        {
            if (Oms_DS_Stop_Cnt < 5000)
            {
                Oms_DS_Stop_Cnt++;
            }
            else
            {
                Oms_DS_Stop_Cnt = 0;
                errors1 |= 0x0002;      //周期BIT故障
                errors1 |= 0x0020;      //堵转故障
                run_selfstop();
            }
        }
        else
        {
            if (Oms_DS_Stop_Cnt > 1)
                Oms_DS_Stop_Cnt--;
            else
                Oms_DS_Stop_Cnt = 0;
        }
/***********************新增低速保护***********************/

/***********************检测故障（基于锁存标志，不会漏掉瞬态故障）***********************/
        if(IFtoSMO_Switch == 1)
        {
            if ( (EPwm1Regs.TZFLG.bit.OST == 1) ||
                 (EPwm2Regs.TZFLG.bit.OST == 1) ||
                 (EPwm3Regs.TZFLG.bit.OST == 1) )
            {
                errors1 |= 0x0040;  //相电流过流故障位-TZ
                errors1 |= 0x0002; //周期BIT故障
                errors2 |= 0x0080; //严重故障
            }
        }
/***********************检测故障（基于锁存标志，不会漏掉瞬态故障）***********************/

    //恢复停机程序
    if (run_stop_flag == 1)         //进入停机保护程序
    {
        StateTest.StartCmd = 0;
        AsrPI.Speed_Ref = 0;
        GlobleFlag.b_ClrParamEn = 1;
        DisablePWM();
        //延时15S判断，15S后结合参数检测，清除故障标志，及停机标志
        if(run_stop_cnt<15000)
        {
            run_stop_cnt++;
        }
        else
        {

            //母线过流恢复
              if(Idc_up<15) //低于3A恢复
              {
                  if(idc_stop_HF<20)
                  {
                      idc_stop_HF++;
                  }else
                  {
                      idc_stop_HF = 0;
                      errors1 &= 0xFF7F;       //清母线过流停机故障；
                  }
              }else
              {
                  idc_stop_HF = 0;
              }

              ////电机温度恢复
              if(temp_control_up<100)
              {
                  if(temp_stop_HF<1500)
                  {
                      temp_stop_HF++;
                  }else
                  {
                      temp_stop_HF = 0;
                      errors2 &= 0xFFF7;      //清过热停机故障；
                  }
              }
              else
              {
                  temp_stop_HF = 0;
              }

            //相电流过流恢复
            if((ia_up<100)&&(ib_up<100)&&(ic_up<100))
            {
                if(iac_stop_HF<20)
                {
                    iac_stop_HF++;
                }else
                {
                    iac_stop_HF = 0;
                    errors1 &= 0xFFBF;       //清相电流过流停机故障；
                }
            }else
            {
                iac_stop_HF  = 0;
            }

            if (PLL.PllESpeed_M == 0)
            {
                errors2 &= 0xFFDF;      //堵转恢复
                errors2 &= 0xFFEF;      //失步恢复
            }

            //母线电压
             if ((Udc_up >= 300) && (Udc_up < 1000))
             {
                 if (udc_stop_HF < 20)
                 {
                     udc_stop_HF++;
                 }
                 else
                 {
                     udc_stop_HF = 0;
                     errors2 &= 0xFFFC;        //清过压停机故障
                 }
             }
             else
             {
                 udc_stop_HF = 0;
             }

            //清标志;
            if( ((errors1&0x0080)==0)&&((errors2&0x0008)==0)&&((errors1&0x0040)==0)&&((errors2&0x0002)==0)&&((errors2&0x0001)==0) )
            {
                 run_stop_flag = 0;
                 run_stop_cnt = 0;           //故障全部清除后，清0，再重新判断10S
                 errors2 &= 0xFF7F;         //清除严重故障；
                 errors1 &= 0xFFFD;         //清除周期BIT故障；
            }
        }

    }
    else
    {
        Run_speed();
    }
}

void Run_speed(void)
{
      if(Model == 1)                    //正常运行
      {
          if(command==0)                //停机
          {
              StopCommond();
          }
          else
          {
              StartCommond();//1-2-3:3.2KW   4-5-6:4KW  7-8:2KW
              speed_set();
          }
      }
}

void speed_set(void)
{
/**************实时功率计算***************/
        ACPower_Temp = (Udc_up*Idc_up*2);               //运行功率计算

        ACPower += ((ACPower_Temp - ACPower)>>3);
        if(ACPower<0)
        {
            ACPower = 0;
        }
/**************实时功率计算***************/

    if(run_JE_flag == 0)
      {
        if(command==0x03)           //低档
         {
            SpeedCommond(Speedtest);
           if((Motor_Number==11)||(Motor_Number==12))//供油泵
           {
              SpeedCommond(4000);
              ACPowerLim = 40000;
           }
           if((Motor_Number==13))//散热泵
           {
              SpeedCommond(5000);
              ACPowerLim = 40000;
           }
         }
         if(command == 0x06)        //高档
         {
             if((Motor_Number==11)||(Motor_Number==12))//供油泵
             {
                 SpeedCommond(8000);
                 ACPowerLim = 40000;
             }
             if((Motor_Number==13))//散热泵
             {
                 SpeedCommond(10500);
                 ACPowerLim = 40000;
             }
         }
      }
    else
    {
          SpeedCommond(3000);
    }

    /******************实际转速设定****************/
        if(StateTest.StartCmd)
       {
           if((ACPower > ACPowerLim))
           {
               if((ACPower > ACPowerLim))           // ACPower=>
               {
                   AsrPI.Speed_Ref -= 1;
                   if(AsrPI.Speed_Ref<=4000)
                   {
                       AsrPI.Speed_Ref= 4000;
                   }
                   POWER_LIM_FLAG = 1;
               }
               else
               {}
               if(AsrPI.Speed_Ref > SpeedRef_Temp)
               {
                   AsrPI.Speed_Ref = SpeedRef_Temp;
               }
               else
               {}
           }
           else
           {
               if(POWER_LIM_FLAG)
               {
                 if(AsrPI.Speed_Ref < SpeedRef_Temp)
                 {
                     AsrPI.Speed_Ref += 1;
                 }
                 else
                 {
                   AsrPI.Speed_Ref = SpeedRef_Temp;
                   POWER_LIM_FLAG = 0;
                 }
               }
               else
               {
                   AsrPI.Speed_Ref = SpeedRef_Temp;
               }
           }

       }
    /******************实际转速设定****************/
}

void Read_adc(void)
{
    //温度求平均
    static sint16 temp_control = 0;
    static sint32 temp_c_sum = 0;
    static uint16 temp_c_cnt = 0;

    uint16 adc_code = AdcSampVal.TmptRead;   // 12位ADC码 0~4095

    // 注意：NTC 是负温度系数，ADC码越大温度越低，ADC码越小温度越高
    if (adc_code >= 3500)
    {
        temp_control = -50;
    }
    else if (adc_code >= 3402)
    {
        // -50℃以下：按 -50~-25℃ 段斜率线性外推
        // 公式：T = -50 + (ADC - 3402) * (25 / (3373 - 3402))
        temp_control = (sint16)(-50 + (((sint32)adc_code - 3402) * 25) / (3373 - 3402));
    }
    else if (adc_code >= 3373)
    {
        // -50℃ ~ -25℃
        temp_control = (sint16)(-50 + (((sint32)adc_code - 3402) * 25) / (3373 - 3402));
    }
    else if (adc_code >= 3292)
    {
        // -25℃ ~ 0℃
        temp_control = (sint16)(-25 + (((sint32)adc_code - 3373) * 25) / (3292 - 3373));
    }
    else if (adc_code >= 3102)
    {
        // 0℃ ~ 25℃
        temp_control = (sint16)(0 + (((sint32)adc_code - 3292) * 25) / (3102 - 3292));
    }
    else if (adc_code >= 2750)
    {
        // 25℃ ~ 50℃
        temp_control = (sint16)(25 + (((sint32)adc_code - 3102) * 25) / (2750 - 3102));
    }
    else if (adc_code >= 2245)
    {
        // 50℃ ~ 75℃
        temp_control = (sint16)(50 + (((sint32)adc_code - 2750) * 25) / (2245 - 2750));
    }
    else if (adc_code >= 1684)
    {
        // 75℃ ~ 100℃
        temp_control = (sint16)(75 + (((sint32)adc_code - 2245) * 25) / (1684 - 2245));
    }
    else if (adc_code >= 1187)
    {
        // 100℃ ~ 125℃
        temp_control = (sint16)(100 + (((sint32)adc_code - 1684) * 25) / (1187 - 1684));
    }
    else if (adc_code >= 813)
    {
        // 125℃ ~ 150℃
        temp_control = (sint16)(125 + (((sint32)adc_code - 1187) * 25) / (813 - 1187));
    }
    else
    {
        // 高于150℃：限幅到150℃
        temp_control = 150;
    }

    // ===== 以下保留原有256次累加平均逻辑 =====
    if (temp_c_cnt < 256)
    {
        temp_c_cnt++;
        temp_c_sum += (sint32)temp_control;
    }
    else
    {
        temp_c_cnt = 0;
        temp_control = (sint16)(temp_c_sum >> 8);
        temp_c_sum = 0;

        if (temp_control >= 0)
        {
            temp_control_up = temp_control;
        }
        else
        {
            temp_control_up = 0x8000 - temp_control;
        }
    }

}

void Flash_Write_Flag(void)
{
    uint16 j = 0 ;
    //若写入不成功，最大允许擦写3次，确保成功。
    uint16 i = 0xAA55;
    FLASH_ST FlashStatus;
    FLASH_ST EraseStatus;
    uint16 *Flash_OFP_ptr;               //OFP加载标记字指针；
    uint16 OFP_Flag_Word= 0;             //加载标记字
    for(j=0;j<3;j++)
    {
        DINT;
        Flash_Erase((SECTORB),&EraseStatus);            //B扇区
        Flash_Program((Uint16*)0x335000,&i,1,&FlashStatus);
        Flash_OFP_ptr = (Uint16 *)0x335000;
        OFP_Flag_Word = *Flash_OFP_ptr;
        EINT;
        if(OFP_Flag_Word == 0xAA55)             //写入成功
        {
            //开启看门狗，复位，保持接收两包，以保证双口RAM数据能够发送完成
            EnableDog();
            DogHoldEn = 0;
            j = 3;
        }
    }
}

void EnableDog(void)
{
    EALLOW;
    SysCtrlRegs.WDCR= 0x0028;
    EDIS;
}

void run_selfstop(void)
{
    //置位停机标志;
    run_stop_flag = 1;
    StateTest.StartCmd = 0;
    AsrPI.Speed_Ref = 0;
    GlobleFlag.b_ClrParamEn = 1;
    DisablePWM();
}


void Init_HW_Fault(void)
{
    EALLOW;

    EPwm1Regs.TZSEL.bit.OSHT1 = 1;  //enable TZ1 for OSHT-GPIO12
    EPwm2Regs.TZSEL.bit.OSHT1 = 1;  //enable TZ1 for OSHT
    EPwm3Regs.TZSEL.bit.OSHT1 = 1;  //enable TZ1 for OSHT

    EPwm1Regs.TZSEL.bit.OSHT2 = 1;  //enable TZ2 for OSHT-GPIO13
    EPwm2Regs.TZSEL.bit.OSHT2 = 1;  //enable TZ2 for OSHT
    EPwm3Regs.TZSEL.bit.OSHT2 = 1;  //enable TZ2 for OSHT


    EPwm1Regs.TZCTL.bit.TZA = TZ_FORCE_LO; // EPWMxA will go low
    EPwm1Regs.TZCTL.bit.TZB = TZ_FORCE_LO; // EPWMxB will go low

    EPwm2Regs.TZCTL.bit.TZA = TZ_FORCE_LO; // EPWMxA will go low
    EPwm2Regs.TZCTL.bit.TZB = TZ_FORCE_LO; // EPWMxB will go low

    EPwm3Regs.TZCTL.bit.TZA = TZ_FORCE_LO; // EPWMxA will go low
    EPwm3Regs.TZCTL.bit.TZB = TZ_FORCE_LO; // EPWMxB will go low

    EDIS;
}
