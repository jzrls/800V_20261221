//**********************************************************************
//*                       基本信息
//* 重庆大学电气工程学院 版权所有（C）All rights reserved.
//*
//* 文件名称: ACR.h
//* 文件标识:
//* 处 理 器: TMS320F2812
//* 当前版本: V0.6
//* 摘    要: DSP2812 电流环PI计算(id和iq)
//**********************************************************************

//**********************************************************************
//----------------------------------版本记录-----------------------------
//* V0.1--2020.09.11--创建文件
//* V0.2--2020.09.30--增加InitACR_Param,初始化ACR的PI参数
//*                   增加StartACR，完成电流环计算
//* V0.3--2020.10.14--将Id和Iq分开，使用一个PI函数即重写电流环PI函数
//*                   修改Ki为IQ13格式,增加注释
//*                   增加电流环参数的赋值函数 ClearACR_PI
//* V0.4--2020.11.03--增加初始角度定位函数
//* V0.5--2020.11.05--增加无传感器函数
//* V0.6--2020.12.11--更新速度斜坡函数，更新滑模和PLL计算顺序
//**********************************************************************
//**********************************************************************
//*                        注释
//*
//**********************************************************************
#include "GlobalVarible.h"
#include "ACR.h"
#include "Math_func.h"


extern uint16 g_k_Curr_SmpToPU; //电流采样转化为标幺的系数

extern sint16 g_UqMax;  //q轴输出电压最大值（IQ14）
extern sint16 g_UqMin;  //q轴输出电压最小值（IQ14）
extern sint16 g_UdMax;  //d轴输出电压最大值（IQ14）
extern sint16 g_UdMin;  //d轴输出电压最小值（IQ14）
extern sint32 g_AcrIntgMax;  //电流环误差积分上限值（IQ13）
extern sint32 g_AcrIntgMin;  //电流环误差积分下限值（IQ13）


extern sint16 m_We_PU          ;//速度标幺值
extern sint16 m_StatInductQ_PU ;//Q轴电感标幺值
extern sint16 m_Posif_PU       ;//转子磁链标幺值
extern sint16 m_UdFeed         ;//D轴前馈量
extern sint16 m_UqFeed         ;//Q轴前馈量
extern sint16 test001;
extern sint16 testIN01 ;
#pragma CODE_SECTION(CalcACR_PI, "ramfuncs");
#pragma CODE_SECTION(StartSensorless, "ramfuncs");

/***********************************************************************
* 函 数 名   : Calc_ACR_PI()
*
* 功能描述 : 电流环PI计算
*
* 输入参数1: ACR_PI_STRUCT *p     电流环结构体变量地址
*
* 返回        ：   无
*
* 函数说明 ：注意PI中IQ格式，Kp为IQ10，Ki为IQ10，输入参数为IQ13，输出为IQ14；
*          注意输入参数为Sint16，输出为Sint16，中间计算变量为Sint32；
*          公式：比例项
*                        Up = Err*Kp； Up限幅为 (Outmin,Outmax);
*               积分项
*                        误差累加 IntgErr = IntgErr +Err;
*                        IntgErr积分限幅 (IntgErrMin,IntgErrMax);
*                        积分项 Ui = IntgErr*Ki;
*               计算结果    U1 = Up + Ui;
*                        U1限幅 Uout (Outmin,Outmax);
***********************************************************************/
void CalcACR_PI(ACR_PI_STRUCT *p)
{
//---------------------------------------------------------------------
//------PID计算积分项输出------------------------------------------------
//---------------------------------------------------------------------
    // 计算误差=参考-反馈(IQ13)
    p->ACR_Err = p->I_Ref - p->I_Fdb;
    //误差积分（IQ13）= 误差累加
    if(1 == p->ACR_Satu_Flg)
    {
        p->ACR_IntgErr = p->ACR_IntgErr + p->ACR_Err;
   }

    // 误差积分限幅(Intgmin,Intgmax) (IQ13)
    if (p->ACR_IntgErr > p->ACR_IntgMax)
        {
           p->ACR_IntgErr = p->ACR_IntgMax;
        }
    else if(p->ACR_IntgErr < p->ACR_IntgMin)
        {
            p->ACR_IntgErr = p->ACR_IntgMin;
        }

    //计算d轴积分项Ui IQ(IQ14) = IntgErr(IQ13) * Ki(IQ5) >> 4 *Ts
    //                        = IntgErr(IQ13) * Ki(IQ5) >> 4 >> 13
    p->ACR_Ui = (sint32)(( (sint64)p->ACR_Ki * (sint64)p->ACR_IntgErr ) >> 17);


//---------------------------------------------------------------------
//------PID计算积分项输出------------------------------------------------
//---------------------------------------------------------------------
    //计算比例项Up  Up(IQ14) = Err(IQ13) * Kp(IQ5) >> 4;
    p->ACR_Up = ( ((sint32)p->ACR_Err) * ((sint32)p->ACR_Kp) ) >> 4;

    // 比例项限幅为(Outmax,Outmin) (IQ14)
    if (p->ACR_Up >= p->ACR_OutMax)
        {
         p->ACR_Up = p->ACR_OutMax;
      //   p->ACR_IntgErr = 0;
        }
    if (p->ACR_Up <= p->ACR_OutMin)
        {
        p->ACR_Up = p->ACR_OutMin;
     //   p->ACR_IntgErr = 0;
        }

//---------------------------------------------------------------------
//------PID计算输出------------------------------------------------
//---------------------------------------------------------------------
    //输出（IQ14） = 积分项（IQ14）+ 比例项（IQ14）
    p->ACR_U1 = (p->ACR_Ui + p->ACR_Up);

    //输出限幅为(Outmax,Outmin) (IQ14)
    if(p->ACR_U1 >= p->ACR_OutMax)
    {
        p->ACR_PidOut = (sint16)p->ACR_OutMax;
        p->ACR_Satu_Flg = 0;
    }
    else if(p->ACR_U1 <= p->ACR_OutMin)
    {
        p->ACR_PidOut =(sint16)p->ACR_OutMin;
        p->ACR_Satu_Flg = 0;
    }
    else
    {
        p->ACR_PidOut = (sint16)p->ACR_U1;
        p->ACR_Satu_Flg = 1;
    }
}

void CalcWD_PI(WD_PI_STRUCT *p)
{
//---------------------------------------------------------------------
//------PID计算积分项输出------------------------------------------------
//---------------------------------------------------------------------
    // 计算误差=参考-反馈(IQ13)
    p->WD_Err = p->WD_Ref - p->WD_Fdb;
    //误差积分（IQ13）= 误差累加
    if(1 == p->WD_Satu_Flg)
    {
        p->WD_IntgErr = p->WD_IntgErr + p->WD_Err;
   }

    // 误差积分限幅(Intgmin,Intgmax) (IQ13)
    if (p->WD_IntgErr > p->WD_IntgMax)
        {
           p->WD_IntgErr = p->WD_IntgMax;
        }
    else if(p->WD_IntgErr < p->WD_IntgMin)
        {
            p->WD_IntgErr = p->WD_IntgMin;
        }

    //计算d轴积分项Ui IQ(IQ14) = IntgErr(IQ13) * Ki(IQ5) >> 4 *Ts
    //                        = IntgErr(IQ13) * Ki(IQ5) >> 4 >> 13
    p->WD_Ui = (sint32)(( (sint64)p->WD_Ki * (sint64)p->WD_IntgErr ) >> 17);


//---------------------------------------------------------------------
//------PID计算积分项输出------------------------------------------------
//---------------------------------------------------------------------
    //计算比例项Up  Up(IQ14) = Err(IQ13) * Kp(IQ5) >> 4;
    p->WD_Up = ( ((sint32)p->WD_Err) * ((sint32)p->WD_Kp) ) >> 4;

    // 比例项限幅为(Outmax,Outmin) (IQ14)
    if (p->WD_Up >= p->WD_OutMax)
        {
         p->WD_Up = p->WD_OutMax;
         p->WD_IntgErr = 0;
        }
    if (p->WD_Up <= p->WD_OutMin)
        {
        p->WD_Up = p->WD_OutMin;
        p->WD_IntgErr = 0;
        }

//---------------------------------------------------------------------
//------PID计算输出------------------------------------------------
//---------------------------------------------------------------------
    //输出（IQ14） = 积分项（IQ14）+ 比例项（IQ14）
    p->WD_U1 = (p->WD_Ui + p->WD_Up);

    //输出限幅为(Outmax,Outmin) (IQ14)
    if(p->WD_U1 >= p->WD_OutMax)
    {
        p->WD_PidOut = (sint16)p->WD_OutMax;
    }
    else if(p->WD_U1 <= p->WD_OutMin)
    {
        p->WD_PidOut =(sint16)p->WD_OutMin;
    }
    else
    {
        p->WD_PidOut = (sint16)p->WD_U1;
    }
}


/***********************************************************************
* 函数名:InitACR_Param_D
*
* 功能描述:完成电流环D轴参数的初始化
*
* 输入参数1: ACR_PI_STRUCT *p      电流环结构体变量地址
*
* 返回值: 无
*
* 函数说明: IdOutMax = 10% * UdMax
*        IqOutmax = UqMax
*        UdMax    = We*Iq*Lq
*        UqMax    = Udc/sqrt(3)
***********************************************************************/
void InitACR_Param_D(ACR_PI_STRUCT *p)
{

    p->ACR_Kp = g_AcrKp;  //给定Kp
    p->ACR_Ki = g_AcrKi;  //给定Ki

    // 限制PI输出最大值
    p->ACR_OutMax = g_UdMax;
    p->ACR_OutMin = g_UdMin;
    p->ACR_Satu_Flg = 1;

    //根据输出限幅设置积分限幅
    if(0 < p->ACR_Ki)
    {
        p->ACR_IntgMax = (p->ACR_OutMax << 17) / p->ACR_Ki;
    }
    else
    {
        p->ACR_IntgMax = 0;
    }
    p->ACR_IntgMin = -p->ACR_IntgMax;

}

/***********************************************************************
* 函数名:InitACR_Param_Q
*
* 功能描述:完成电流环Q轴参数的初始化
*
* 输入参数1: ACR_PI_STRUCT *p      电流环结构体变量地址
*
* 返回值: 无
*
* 函数说明: IdOutMax = 10% * UdMax
*        IqOutmax = UqMax
*        UdMax    = We*Iq*Lq
*        UqMax    = Udc/sqrt(3)
***********************************************************************/
void InitACR_Param_Q(ACR_PI_STRUCT *p)
{

    p->ACR_Kp = g_AcrKp;  //给定Kp
    p->ACR_Ki = g_AcrKi;  //给定Ki
    // 限制PI输出最大值
    p->ACR_OutMax = g_UqMax;
    p->ACR_OutMin = g_UqMin;

    //根据输出限幅设置积分限幅
    if(0 < p->ACR_Ki)
    {
        p->ACR_IntgMax = (p->ACR_OutMax << 17) / p->ACR_Ki;
//        p->ACR_IntgMax = ((p->ACR_OutMax << 17) / p->ACR_Ki) << 1 ; //因3.2kw 电机到3kw转速降到 9200怀疑积分限幅了。
    }
    else
    {
        p->ACR_IntgMax = 0;
    }
    p->ACR_IntgMin = -p->ACR_IntgMax;

}

void InitWD_Param(WD_PI_STRUCT *p)
{

    p->WD_Kp = g_WDKp;  //给定Kp
    p->WD_Ki = g_WDKi;  //给定Ki
    // 限制PI输出最大值
    p->WD_OutMax = g_AngleMax;
    p->WD_OutMin = g_AngleMin;

    //根据输出限幅设置积分限幅
    if(0 < p->WD_Ki)
    {
        p->WD_IntgMax = (p->WD_OutMax << 17) / p->WD_Ki;
//        p->ACR_IntgMax = ((p->ACR_OutMax << 17) / p->ACR_Ki) << 1 ; //因3.2kw 电机到3kw转速降到 9200怀疑积分限幅了。
    }
    else
    {
        p->WD_IntgMax = 0;
    }
    p->WD_IntgMin = -p->WD_IntgMax;

}

/***********************************************************************
* 函数名:ClearACR_Param
*
* 功能描述:完成电流环参数的赋值
*
* 输入参数1: CURRENT_STRUCT *p     电流环结构体变量地址
*
* 返回值: 无
*
* 函数说明: 在开始电流环之前对参数的清零（重复启动时需要）
*          对PI参数赋值
***********************************************************************/
void ClearACR_Param(ACR_PI_STRUCT *p)
{

    // 计算误差清零
    p->ACR_Err = 0;
    // 误差累积清零
    p->ACR_IntgErr = 0;

}

void ClearWD_Param(WD_PI_STRUCT *p)
{

    // 计算误差清零
    p->WD_Err = 0;
    // 误差累积清零
    p->WD_IntgErr = 0;

}


/***********************************************************************
* 函数名:StartSensorless
*
* 功能描述:启动无传感器控制计算
*
* 输入参数1: ADCSAMPLE_STRUCT *p     电流采样结构体变量地址
*
* 返回值: 无
*
* 函数说明: 待检测函数功能
*        待检测函数耗时
***********************************************************************/
void StartSensorless(void)
{
    static sint16 s_SwitchDelay = 0;
    static sint16 s_SwitchCaseCnt = 0;
    static uint16 m_sector = 0;
    static uint16 m_sector_cnt = 0;
    static sint16 FW_angle_rad = 0;
    static uint16 OpenCloseTimerout = 0;

    sint32 In1_2 = 0;
    sint32 In2_2 = 0;
    sint16 Id_Ref_Temp = 0;

    g_ACRCNT ++;    // 电流环计算次数

    //AD采样值1对应（3/0.6）/4096/0.03075=0.03968A，AdcSampVal.IaMeas值1对应0.006247175A
    AdcSampVal.IaMeas = (sint16)((((sint32)(AdcSampVal.IaRead - AdcSampVal.IaMeasOffset)) * g_k_Curr_SmpToPU) >> 10);  //已标幺，,LYF,ZXY,XDX
    AdcSampVal.IcMeas = (sint16)((((sint32)(AdcSampVal.IcRead - AdcSampVal.IcMeasOffset)) * g_k_Curr_SmpToPU) >> 10);  //已标幺,LYF,ZXY,XDX
    AdcSampVal.IbMeas = 0 - AdcSampVal.IcMeas - AdcSampVal.IaMeas;                                                     //计算Ib电流

//    Is.A = AdcSampVal.IaMeas;    //将实际电流标幺值给到坐标变换结构体变量
//    Is.B = AdcSampVal.IbMeas;
//    Is.C = AdcSampVal.IcMeas;

    Is.A = AdcSampVal.IaMeas;    //将实际电流标幺值给到坐标变换结构体变量
    Is.B = AdcSampVal.IcMeas;
    Is.C = AdcSampVal.IbMeas;

    iau0 = (sint16)(((sint32)(AdcSampVal.IaRead - AdcSampVal.IaMeasOffset)*379)>>12);
    if(iau0>ia_up)
    {
        ia_up = ia_up + ((iau0-ia_up+1)>>1);
    }

    ibu0 = 0-(AdcSampVal.IaRead - AdcSampVal.IaMeasOffset)-(AdcSampVal.IcRead - AdcSampVal.IcMeasOffset);
    ibu0 = (sint16)(((sint32)(ibu0)*379)>>12);

    if(ibu0>ib_up)
    {
        ib_up = ib_up + ((ibu0-ib_up+1)>>1);
    }


    icu0 = (sint16)(((sint32)(AdcSampVal.IcRead - AdcSampVal.IcMeasOffset)*379)>>12);
    if(icu0>ic_up)
    {
        ic_up = ic_up + ((icu0-ic_up+1)>>1);
    }


    Calc_Clark(&Is);   //Clark变换

    //滑模计算程序
    SMO.SmoIalpha = Is.Alpha;    //将alpha和beta轴电流给到滑模结构体变量
    SMO.SmoIbeta = Is.Beta;
    SMO.SmoUalpha = Us.Alpha;    //将alpha和beta轴电压给到滑模结构体变量
    SMO.SmoUbeta = Us.Beta;
    SmoCalc(&SMO);
    //锁相环计算角度测试程序
    PLL.SmoEUalpha = SMO.SmoEUalpha;    //将滑模输出的alpha和beta轴观测电压给到锁相环结构体变量
    PLL.SmoEUbeta = SMO.SmoEUbeta;
    //PLL计算角度
    PllCalc(&PLL);
    //电角度补偿，为使用IQ14格式的atan2PU库函数，需要将两个输出参数转换为Q14格式，由于fc为频率，乘以2pi转换为角频率，
    //计算结果为Q14角度标幺值：（±16384对应±2pi）即（±8192对应±pi），左移两位将其转换为（±32768对应±pi）
    AngleAdd_test = (sint16)(_IQ14atan2PU(((sint32)PLL.PllESpeed << 14), (((sint32)SMO.SmoVol_fc * 3217) << 5)) << 2);

//    Rslvr.theta_read = AD2S1210_ReadPos(0x0000);
//    Calc_Angle(&Rslvr);

//    if(1 == IFtoSMO_Switch)
//    {
//        if(PLL.PllESpeed_M < 1000)
//        {
//            g_AngleDiff = 0;
//        }
////        else if((PLL.PllESpeed_M >= 1000)&&(PLL.PllESpeed_M <=4000))
////        {
////            g_AngleDiff =  -(sint16)(((sint32)PLL.PllESpeed_M * 1365)>>10) + 1333;
////        }
//        else if((PLL.PllESpeed_M >= 1000)&&(PLL.PllESpeed_M <=12000))
//        {
//            //g_AngleDiff =  -(sint16)(((sint32)PLL.PllESpeed_M * 745)>>10) + 727;
//            g_AngleDiff =  -(sint16)(((sint32)PLL.PllESpeed_M * 1100)>>10) + 1600;
//        }
//        else if(PLL.PllESpeed_M > 12000)
//        {
//            g_AngleDiff = -8000;
//        }
//        else{}
//    }
//    g_AngleDiff = -2000;
    PLL.PllEThetaOut = PLL.PllTheta + AngleAdd_test + g_AngleDiff;
    //PLL.PllEThetaOut = PLL.PllTheta ;//+ AngleAdd_test;
    //滑模计算结束
 //   test001 = Rslvr.theta - PLL.PllEThetaOut;
    //若未切换到闭环，使用角度自增，切换后使用观测器角度
    if(IFtoSMO_Switch == 0)
    {
        //IF开环给定角度
        Angle_VF = Angle_VF + Angle_Step;    //角度自增
        Is.Theta = Angle_VF;  //将位置信息给到坐标变换结构体
        Us.Theta = Angle_VF;  //将位置信息给到坐标变换结构体

    }
    else
    {
        //观测器给定角度
        Is.Theta = PLL.PllEThetaOut;    //将观测角度给到坐标变换结构体
        Angle_VF = PLL.PllEThetaOut;    //Angle_VF仍然跟随变化
    }

    Calc_Park(&Is);    //Park变换

    AcrPI_D.I_Fdb = Is.D;    //电流值给到ACR结构体变量
    AcrPI_Q.I_Fdb = Is.Q;

    ///////限制D轴电压PI输出最大值不超过母线电压标幺值1/根号3
    AcrPI_D.ACR_OutMax = Vdc_Over_Sqrt_Three;
    AcrPI_D.ACR_OutMin = -Vdc_Over_Sqrt_Three;
    ///根据输出限幅值设置积分限幅
    if(0 < AcrPI_D.ACR_Ki)
    {
        AcrPI_D.ACR_IntgMax = (AcrPI_D.ACR_OutMax << 17) / AcrPI_D.ACR_Ki;
    }
    else
    {
        AcrPI_D.ACR_IntgMax = 0;
    }
    AcrPI_D.ACR_IntgMin = - AcrPI_D.ACR_IntgMax;
    ////限制Q轴电压PI输出最大值不超过VS2-UD2
    In1_2 = _IQ14mpy(Vdc_Over_Sqrt_Three,Vdc_Over_Sqrt_Three);
    In2_2 = _IQ14mpy(AcrPI_D.ACR_PidOut,AcrPI_D.ACR_PidOut);

    AcrPI_Q.ACR_OutMax = _IQ14sqrt(In1_2 - In2_2);
    AcrPI_Q.ACR_OutMin = -AcrPI_Q.ACR_OutMax;
    ////根据输出限幅设置积分限幅
    if(0 < AcrPI_Q.ACR_Ki)
    {
        AcrPI_Q.ACR_IntgMax = (AcrPI_Q.ACR_OutMax << 17) / AcrPI_Q.ACR_Ki;
    }
    else
    {
        AcrPI_Q.ACR_IntgMax = 0;
    }
    AcrPI_Q.ACR_IntgMin = -AcrPI_Q.ACR_IntgMax;

    //计算PID
    CalcACR_PI(&AcrPI_D);    //计算D轴电流环
    CalcACR_PI(&AcrPI_Q);    //计算Q轴电流环

    Us.D =  (sint32)(((sint64)AcrPI_D.ACR_PidOut << 14) / Vdc_Over_Sqrt_Three);    //将ACR输出给到坐标变化结构体变量
    Us.Q =  (sint32)(((sint64)AcrPI_Q.ACR_PidOut << 14) / Vdc_Over_Sqrt_Three);

    //切换到无感后计算角度补偿
    if(IFtoSMO_Switch != 0)
    {
      //  Us.Theta = PLL.PllEThetaOut + (sint16)(((sint32)PLL.PllESpeed_M * 671) >> 10);   //4对极
       // Us.Theta = PLL.PllEThetaOut + (sint16)(((sint32)PLL.PllESpeed_M * 1006) >> 10);   //6对极
//           Us.Theta = PLL.PllEThetaOut + (sint16)(((sint32)PLL.PllESpeed_M * 335) >> 10);   //2对极 335
        Us.Theta = PLL.PllEThetaOut + (sint16)(((sint32)PLL.PllESpeed_M * 503) >> 10);   //3对极 503
     //   Us.Theta = PLL.PllEThetaOut + (sint16)(((sint32)PLL.PllESpeed_M * 838) >> 10);   //5对极 335
    }

    Calc_IPark(&Us);    //IPark变换

    SVPWM.Ualpha = Us.Alpha;    //将参考UAlpha、UBeta给到SVPWM结构体变量
    SVPWM.Ubeta = Us.Beta;
    SVPWM.PriodValue = g_PWMCtrPeriod;
    CalcSVPWM(&SVPWM);    //计算SVPWM
    //更新PWM占空比
   // UpdatePWM_Duty(SVPWM.CompValue1 , SVPWM.CompValue2 , SVPWM.CompValue3);
    UpdatePWM_Duty(SVPWM.CompValue1 , SVPWM.CompValue3 , SVPWM.CompValue2);

 //   UpdatePWM_Duty(testIN01 , testIN01 , testIN01);

    //速度环部分，电流环达到设定运行次数后进入
    if( CURRLOOPCNT <= g_ACRCNT)
    {
        //判断是否切换到闭环和速度给定是否为0
        if((0 == IFtoSMO_Switch) && (0 != AsrPI.Speed_Ref))
        {
            //当未切换到闭环并且给定转速不为0时开环拉到切换速度点
            //速度给定斜坡增加
            if(FOCtoSMO_Theta_Switch == 1)
            {
              CalcRamp16_Seconds(CUTSPEED, g_SpeedSlope_open, &Speed_Ramp, &AsrPI.Speed_Ramp);
            }
              //当速度斜坡给定增加到速度切换点时延时计数器开始计数，否则清零延时计数器
            if(AsrPI.Speed_Ramp == CUTSPEED)
            {
                s_SwitchDelay++;
            }
            else
            {
                s_SwitchDelay = 0;
            }
        }

        //判断是否切换到闭环
        if(IFtoSMO_Switch == 0)
        {
            if(FOCtoSMO_Theta_Switch == 0)
            {
                Angle_Step = 0;
                switch(m_sector)
                {
                // 扇区1(0,60°)  电角度
                case 0:
                    Angle_VF = -5463;//90°
                    break;
                // 扇区2(60,120°)
                case 1:
                    Angle_VF = -5463;//150°
                    break;
                // 扇区3(120,180°)
                case 2:
                    Angle_VF = 0;//210°
                    break;
                // 扇区4(180,240°)
                case 3:
                    Angle_VF = 0;//270
                    break;
                // 扇区5(240,300°)
                case 4:
                    Angle_VF = 0;//330°
                    break;
                // 扇区6(300,360°)
                case 5:
                    Angle_VF = 0;
                    break;
                default:
                    break;
                }
                ////100ms
                m_sector_cnt++;
                if(m_sector_cnt > 1999)
                {
                    m_sector_cnt = 0;
                    m_sector++;
                }
                if(m_sector > 5)
                {
                    FOCtoSMO_Theta_Switch = 1;
                    Angle_VF = 0;
                    m_sector = 0;
                    m_sector_cnt = 0;
                }
            }
            else
            {
                //未切换到闭环时，根据电机极对数和给定转速计算所需角度步长
                Angle_Step = ((sint32)AsrPI.Speed_Ramp * pMTParam->MT_PolePairs * 14) >> 8;
            }

            //DQ轴电流给定为设定值
            AcrPI_D.I_Ref = (sint16)(((sint32)IF_CURRENT * 819200) / pDRVParam->OEM_RateCurrent);
            AcrPI_Q.I_Ref = 0;
        }
        else
        {
            //切换到闭环后限制最低速度为速度切换点
            if(AsrPI.Speed_Ref <= CUTSPEED)
           {
                //若给定速度小于切换点速度，将速度限制在切换速度点
                CalcRamp16_Seconds(CUTSPEED, g_SpeedSlope_open, &Speed_Ramp, &AsrPI.Speed_Ramp);
                //调试用，给多少转多少
//                CalcRamp16_Seconds(AsrPI.Speed_Ref, g_SpeedSlope, &Speed_Ramp, &AsrPI.Speed_Ramp);
           }
           else
           {
               //若给定速度大于切换点速度，速度斜坡 函数由给定速度控制
               if(AsrPI.Speed_Ref > AsrPI.Speed_Ramp)
               {
                   CalcRamp16_Seconds(AsrPI.Speed_Ref, g_SpeedSlope_close, &Speed_Ramp, &AsrPI.Speed_Ramp);
               }
               else
               {
                   CalcRamp16_Seconds(AsrPI.Speed_Ref, g_SpeedSlope_close_down, &Speed_Ramp, &AsrPI.Speed_Ramp);
               }
           }

            //计算速度环，使用锁相环估算速度进行计算
            StartASR(PLL.PllESpeed_M, AcrPI_Q.ACR_Satu_Flg);

            ///////////增加弱磁算法
//            PID_fw.WD_Fdb = Norm(AcrPI_D.ACR_PidOut,AcrPI_Q.ACR_PidOut);
//            PID_fw.WD_Ref = Vdc_Over_Sqrt_ThreeLim;
//
//            CalcWD_PI(&PID_fw);
//
//            FW_angle_rad = MATH_PI_OVER_TWO_IQ - PID_fw.WD_PidOut;
//            if(AsrPI.ASR_PidOut >= 0)
//            {
//                Id_Ref_Temp = (sint16)(((sint32)Cos((sint16)FW_angle_rad)*AsrPI.ASR_PidOut)>>14);
//            }
//            else
//            {
//                Id_Ref_Temp = (sint16)(((sint32)Cos((sint16)FW_angle_rad)*AsrPI.ASR_PidOut)>>14);
//            }
//
//            if(Abs(Id_Ref_Temp)>=1000)
//            {
//                AcrPI_D.I_Ref = -1000;
//            }
//            else
//            {
//                AcrPI_D.I_Ref = Id_Ref_Temp;
//            }

            //AcrPI_Q.I_Ref = (sint16)(((sint32)Sin((sint16)FW_angle_rad)*AsrPI.ASR_PidOut)>>14);
            AcrPI_Q.I_Ref = AsrPI.ASR_PidOut;
            AcrPI_D.I_Ref = 0;
        }
        //自动切换程序
        if((IFtoSMO_Switch == 0)&&(s_SwitchDelay >= CUT_KEEPTIME))
        {
            OpenCloseTimerout++;
        }
        else
        {
            OpenCloseTimerout = 0;
        }

        if(     ((Abs(AsrPI.Speed_Ramp - PLL.PllESpeed_M) < 50) &&
                (IFtoSMO_Switch == 0) &&
                (s_SwitchDelay >= CUT_KEEPTIME))||(OpenCloseTimerout>=200))
        {
            //未切换到闭环且估算电机速度和给定速度之差小于50的情况下，在切换点保持设定时间后，切换计数器开始计数
            s_SwitchCaseCnt ++;
            //保持上述情况稳定运行20ms左右后开始切换闭环
            if(s_SwitchCaseCnt >= 20 ||(OpenCloseTimerout>=200))
            {
               ////速度环输出赋给初始值
               AsrPI.ASR_Err = 0;
               AsrPI.ASR_IntgErr = (((sint64)(AcrPI_D.I_Ref) << 16)/ AsrPI.ASR_Ki);
               AsrPI.ASR_Ii = AcrPI_D.I_Ref;
               AsrPI.ASR_I1 = AcrPI_D.I_Ref;
               AsrPI.ASR_PidOut = AcrPI_D.I_Ref;
               ////////////////////////
                //闭环切换标志位置1
               IFtoSMO_Switch = 1;
               //各计数器清零，方便下次切换
               s_SwitchDelay = 0;
               s_SwitchCaseCnt = 0;
               OpenCloseTimerout = 0;

               m_sector = 0;
               m_sector_cnt = 0;

            }
        }
        else
        {
            //在20ms时间内若有不稳定情况则将计数器清零等待稳定情况
            s_SwitchCaseCnt = 0;
        }
        //运行完速度环后将电流环计数器清零
        g_ACRCNT = 0;
    }
}

void StartSensorACR(void)
{
    sint32 In1_2 = 0;
    sint32 In2_2 = 0;

    g_ACRCNT ++;    // 电流环计算次数

    //AD采样值1对应（3/0.6）/4096/0.03075=0.03968A，AdcSampVal.IaMeas值1对应0.006247175A
    AdcSampVal.IaMeas = (sint16)((((sint32)(AdcSampVal.IaRead - AdcSampVal.IaMeasOffset)) * g_k_Curr_SmpToPU) >> 10);  //已标幺，,LYF,ZXY,XDX
    AdcSampVal.IcMeas = (sint16)((((sint32)(AdcSampVal.IcRead - AdcSampVal.IcMeasOffset)) * g_k_Curr_SmpToPU) >> 10);  //已标幺,LYF,ZXY,XDX
    AdcSampVal.IbMeas = 0 - AdcSampVal.IcMeas - AdcSampVal.IaMeas;                                                     //计算Ib电流

    Is.A = AdcSampVal.IaMeas;    //将实际电流标幺值给到坐标变换结构体变量
    Is.B = AdcSampVal.IbMeas;
    Is.C = AdcSampVal.IcMeas;

    iau0 = (sint16)(((sint32)(AdcSampVal.IaRead - AdcSampVal.IaMeasOffset)*313)>>10);

    if(iau0>ia_up)
    {
        ia_up = ia_up + ((iau0-ia_up+1)>>1);
    }

    ibu0 = 0-(AdcSampVal.IaRead - AdcSampVal.IaMeasOffset)-(AdcSampVal.IcRead - AdcSampVal.IcMeasOffset);
    ibu0 = (sint16)(((sint32)(ibu0)*313)>>10);


    if(ibu0>ib_up)
    {
        ib_up = ib_up + ((ibu0-ib_up+1)>>1);
    }

    icu0 = (sint16)(((sint32)(AdcSampVal.IcRead - AdcSampVal.IcMeasOffset)*313)>>10);
    if(icu0>ic_up)
    {
        ic_up = ic_up + ((icu0-ic_up+1)>>1);
    }


    Calc_Clark(&Is);   //Clark变换

    //滑模计算程序
//    SMO.SmoIalpha = Is.Alpha;    //将alpha和beta轴电流给到滑模结构体变量
//    SMO.SmoIbeta = Is.Beta;
//    SMO.SmoUalpha = Us.Alpha;    //将alpha和beta轴电压给到滑模结构体变量
//    SMO.SmoUbeta = Us.Beta;
//    SmoCalc(&SMO);
    //锁相环计算角度测试程序
//    PLL.SmoEUalpha = SMO.SmoEUalpha;    //将滑模输出的alpha和beta轴观测电压给到锁相环结构体变量
//    PLL.SmoEUbeta = SMO.SmoEUbeta;
    //PLL计算角度
//    PllCalc(&PLL);
    //电角度补偿，为使用IQ14格式的atan2PU库函数，需要将两个输出参数转换为Q14格式，由于fc为频率，乘以2pi转换为角频率，
    //计算结果为Q14角度标幺值：（±16384对应±2pi）即（±8192对应±pi），左移两位将其转换为（±32768对应±pi）
//    AngleAdd_test = (sint16)(_IQ14atan2PU(((sint32)PLL.PllESpeed << 14), (((sint32)SMO.SmoVol_fc * 3217) << 5)) << 2);

//    Rslvr.theta_read = AD2S1210_ReadPos(0x0000);
//    Calc_Angle(&Rslvr);

  //  Rslvr.theta = 0;

   // Is.Theta = Rslvr.theta ;
    Angle_VF = Angle_VF + Angle_Step;    //角度自增
    Is.Theta = Angle_VF;  //将位置信息给到坐标变换结构体
    Us.Theta = Angle_VF;  //将位置信息给到坐标变换结构体

    //滑模计算结束
    Calc_Park(&Is);    //Park变换

    AcrPI_D.I_Fdb = Is.D;    //电流值给到ACR结构体变量
    AcrPI_Q.I_Fdb = Is.Q;

//    ///////限制D轴电压PI输出最大值不超过母线电压标幺值1/根号3
    AcrPI_D.ACR_OutMax = Vdc_Over_Sqrt_Three;
    AcrPI_D.ACR_OutMin = -Vdc_Over_Sqrt_Three;
    ///根据输出限幅值设置积分限幅
    if(0 < AcrPI_D.ACR_Ki)
    {
        AcrPI_D.ACR_IntgMax = (AcrPI_D.ACR_OutMax << 17) / AcrPI_D.ACR_Ki;
    }
    else
    {
        AcrPI_D.ACR_IntgMax = 0;
    }
    AcrPI_D.ACR_IntgMin = - AcrPI_D.ACR_IntgMax;
    ////限制Q轴电压PI输出最大值不超过VS2-UD2
    In1_2 = _IQ14mpy(Vdc_Over_Sqrt_Three,Vdc_Over_Sqrt_Three);
    In2_2 = _IQ14mpy(AcrPI_D.ACR_PidOut,AcrPI_D.ACR_PidOut);

    AcrPI_Q.ACR_OutMax = _IQ14sqrt(In1_2 - In2_2);
    AcrPI_Q.ACR_OutMin = -AcrPI_Q.ACR_OutMax;
    ////根据输出限幅设置积分限幅
    if(0 < AcrPI_Q.ACR_Ki)
    {
        AcrPI_Q.ACR_IntgMax = (AcrPI_Q.ACR_OutMax << 17) / AcrPI_Q.ACR_Ki;
    }
    else
    {
        AcrPI_Q.ACR_IntgMax = 0;
    }
    AcrPI_Q.ACR_IntgMin = -AcrPI_Q.ACR_IntgMax;

    //计算PID
    CalcACR_PI(&AcrPI_D);    //计算D轴电流环
    CalcACR_PI(&AcrPI_Q);    //计算Q轴电流环

    Us.D =  (sint32)(((sint64)AcrPI_D.ACR_PidOut << 14) / Vdc_Over_Sqrt_Three);    //将ACR输出给到坐标变化结构体变量
    Us.Q =  (sint32)(((sint64)AcrPI_Q.ACR_PidOut << 14) / Vdc_Over_Sqrt_Three);

//    Us.D =  AcrPI_D.ACR_PidOut;    //将ACR输出给到坐标变化结构体变量
//    Us.Q =  AcrPI_Q.ACR_PidOut;

    //切换到无感后计算角度补偿
//    if(IFtoSMO_Switch != 0)
//    {
//  //      Us.Theta = PLL.PllEThetaOut + (sint16)(((sint32)PLL.PllESpeed_M * 671) >> 10);   //4对极
//           Us.Theta = PLL.PllEThetaOut + (sint16)(((sint32)PLL.PllESpeed_M * 335) >> 10);   //2对极 335
//    }
//    Us.Theta = Rslvr.theta;
    Calc_IPark(&Us);    //IPark变换

    SVPWM.Ualpha = Us.Alpha;    //将参考UAlpha、UBeta给到SVPWM结构体变量
    SVPWM.Ubeta = Us.Beta;
    SVPWM.PriodValue = g_PWMCtrPeriod;
    CalcSVPWM(&SVPWM);    //计算SVPWM
    //更新PWM占空比
    UpdatePWM_Duty(SVPWM.CompValue1 , SVPWM.CompValue2 , SVPWM.CompValue3);

   // UpdatePWM_Duty(testIN01 , testIN01 , testIN01);

    //速度环部分，电流环达到设定运行次数后进入
    if( CURRLOOPCNT <= g_ACRCNT)
    {
//            //若给定速度大于切换点速度，速度斜坡 函数由给定速度控制
//            CalcRamp16_Seconds(AsrPI.Speed_Ref, g_SpeedSlope_close, &Speed_Ramp, &AsrPI.Speed_Ramp);
//
//            //计算速度环，使用锁相环估算速度进行计算
//            StartASR(PLL.PllESpeed_M, AcrPI_Q.ACR_Satu_Flg);
//
//            ///////////增加弱磁算法
//            PID_fw.WD_Fdb = Norm(AcrPI_D.ACR_PidOut,AcrPI_Q.ACR_PidOut);
//            PID_fw.WD_Ref = Vdc_Over_Sqrt_ThreeLim;
//
//            CalcWD_PI(&PID_fw);
//
//            FW_angle_rad = MATH_PI_OVER_TWO_IQ - PID_fw.WD_PidOut;
//            if(AsrPI.ASR_PidOut >= 0)
//            {
//                Id_Ref_Temp = (sint16)(((sint32)Cos((sint16)FW_angle_rad)*AsrPI.ASR_PidOut)>>14);
//            }
//            else
//            {
//                Id_Ref_Temp = (sint16)(((sint32)Cos((sint16)FW_angle_rad)*AsrPI.ASR_PidOut)>>14);
//            }
//
//            if(Abs(Id_Ref_Temp)>=1000)
//            {
//                AcrPI_D.I_Ref = -1000;
//            }
//            else
//            {
//                AcrPI_D.I_Ref = Id_Ref_Temp;
//            }
//
//            AcrPI_Q.I_Ref = (sint16)(((sint32)Sin((sint16)FW_angle_rad)*AsrPI.ASR_PidOut)>>14);
        CalcRamp16_Seconds(CUTSPEED, g_SpeedSlope_open, &Speed_Ramp, &AsrPI.Speed_Ramp);
        //未切换到闭环时，根据电机极对数和给定转速计算所需角度步长
        Angle_Step = ((sint32)AsrPI.Speed_Ramp * pMTParam->MT_PolePairs * 19) >> 8;

            AcrPI_D.I_Ref = 0;
            AcrPI_Q.I_Ref = (sint16)(((sint32)IF_CURRENT * 819200) / pDRVParam->OEM_RateCurrent);
        //    AcrPI_Q.I_Ref = 40;
            //运行完速度环后将电流环计数器清零
        g_ACRCNT = 0;
    }
}

//--------------------------end of file -------------------

