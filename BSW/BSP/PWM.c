//***************************************************************************
// 重庆大学电气工程学院 版权所有（C）All rights reserved.
//***************************************************************************
//  文件名: PWM.c

// 文件版本: 1.0

// 文件描述: DSP2812 PWM初始化、PWM使能、禁止PWM、死区时间设定、计数器周期设定函数、占空比更新函数

//***************************************************************************
//----------------------------------版本记录---------------------------------
// 1.0--zxy-2020.8.12--初始发布
// 1.1--zxy-2020.8.20--添加初始化函数、使能PWM函数，删除死区时间设定函数
// 1.1--zxy-2020.9.10--添加PWM周期设定函数，删除PWM更新函数，修改函数接口
// 1.2--zxy-2020.10.11--修改函数接口，增加PWM占空比更新函数
//***************************************************************************

//**********************************************************************
//*                        注释                                        *
//*
//**********************************************************************

#include <PWM.h>

/***********************************************************************
* 函 数 名: Initpwm()
*
* 功能描述: PWM初始化配置
*
* 输入参数1：uint16 PeriodTime 周期时间，单位0.1us, 1000对应100us
* 范           围：100.0~250.0us     对应10kHz~4kHz
* 默   认    值：100.0us
*
* 输入参数2：uint16 DeadTime   死区时间，单位0.01us 300对应3us
* 范           围：3.00~5.00us
* 默   认    值：3.00us
*
* 输入参数3：boolean bActivePolarity 有效极性
* 范           围：= TRUE高电平有效；
*         = FALSE低电平有效；
* 默   认    值：TRUE 高有效
*
*
* 输出参数： boolean
*
* 函数说明:
***********************************************************************/
void Initpwm(uint16 PeriodTime , uint16 DeadTime)
{
    uint16 m_PRD;
    ///
    EALLOW;
    EPwm1Regs.TZCTL.bit.TZA = TZ_FORCE_LO;
    EPwm1Regs.TZCTL.bit.TZB = TZ_FORCE_LO;
    EPwm2Regs.TZCTL.bit.TZA = TZ_FORCE_LO;
    EPwm2Regs.TZCTL.bit.TZB = TZ_FORCE_LO;
    EPwm3Regs.TZCTL.bit.TZA = TZ_FORCE_LO;
    EPwm3Regs.TZCTL.bit.TZB = TZ_FORCE_LO;

    EPwm1Regs.TZSEL.bit.OSHT1 = 1; // adjust duty for output EPWM1A
    EPwm2Regs.TZSEL.bit.OSHT1 = 1; // adjust duty for output EPWM2A
    EPwm3Regs.TZSEL.bit.OSHT1 = 1; // adjust duty for output EPWM3A

    EPwm1Regs.TZFRC.bit.OST = 1;  // 01: Force continuous low on output A
    EPwm2Regs.TZFRC.bit.OST = 1;  // 01: Force continuous low on output A
    EPwm3Regs.TZFRC.bit.OST = 1;  // 01: Force continuous low on output A
    EDIS;

    m_PRD =  (uint16)((PeriodTime * 15) >> 3);
    ////EPWM1
    EPwm1Regs.TBPRD = m_PRD; // Period = 1600 TBCLK counts
    EPwm1Regs.TBPHS.half.TBPHS = 0; // Set Phase register to zero
    EPwm1Regs.TBCTL.bit.CTRMODE = TB_COUNT_UPDOWN; // Symmetrical mode
    EPwm1Regs.TBCTL.bit.PHSEN = TB_DISABLE; // Master module
    EPwm1Regs.TBCTL.bit.PRDLD = TB_SHADOW;
    EPwm1Regs.TBCTL.bit.SYNCOSEL = TB_CTR_ZERO; // Sync down-stream module
    EPwm1Regs.TBCTL.bit.CLKDIV = TB_DIV2; // 2分频
    EPwm1Regs.TBCTL.bit.HSPCLKDIV = TB_DIV2; // 2分频

    EPwm1Regs.CMPCTL.bit.SHDWAMODE = CC_SHADOW;
    EPwm1Regs.CMPCTL.bit.SHDWBMODE = CC_SHADOW;
    EPwm1Regs.CMPCTL.bit.LOADAMODE = CC_CTR_ZERO; // load on CTR=Zero
    EPwm1Regs.CMPCTL.bit.LOADBMODE = CC_CTR_ZERO; // load on CTR=Zero

    EPwm1Regs.AQCTLA.bit.CAU = AQ_SET; // set actions for EPWM1A
    EPwm1Regs.AQCTLA.bit.CAD = AQ_CLEAR;

//    EPwm1Regs.AQCTLB.bit.CBU = AQ_SET; // set actions for EPWM1A
//    EPwm1Regs.AQCTLB.bit.CBD = AQ_CLEAR;

//    EPwm1Regs.AQCTLB.bit.CBU = AQ_CLEAR; // set actions for EPWM1A
//    EPwm1Regs.AQCTLB.bit.CBD = AQ_SET;

   // EPwm1Regs.DBCTL.bit.IN_MODE = DBA_RED_DBB_FED;
    EPwm1Regs.DBCTL.bit.OUT_MODE = DB_FULL_ENABLE; // enable Dead-band module
    EPwm1Regs.DBCTL.bit.POLSEL = DB_ACTV_HIC; // Active Hi complementary
    EPwm1Regs.DBFED = DeadTime; // FED = 50 TBCLKs
    EPwm1Regs.DBRED = DeadTime; // RED = 50 TBCLKs
    // EPWM Module 2 config
    EPwm2Regs.TBPRD = m_PRD; // Period = 1600 TBCLK counts
    EPwm2Regs.TBPHS.half.TBPHS = 0; // Set Phase register to zero
    EPwm2Regs.TBCTL.bit.CTRMODE = TB_COUNT_UPDOWN; // Symmetrical mode
    EPwm2Regs.TBCTL.bit.PHSEN = TB_ENABLE; // Slave module
    EPwm2Regs.TBCTL.bit.PRDLD = TB_SHADOW;
    EPwm2Regs.TBCTL.bit.SYNCOSEL = TB_SYNC_IN; // sync flow-through
    EPwm2Regs.TBCTL.bit.CLKDIV = TB_DIV2; // 2分频
    EPwm2Regs.TBCTL.bit.HSPCLKDIV = TB_DIV2; // 2分频

    EPwm2Regs.CMPCTL.bit.SHDWAMODE = CC_SHADOW;
    EPwm2Regs.CMPCTL.bit.SHDWBMODE = CC_SHADOW;
    EPwm2Regs.CMPCTL.bit.LOADAMODE = CC_CTR_ZERO; // load on CTR=Zero
    EPwm2Regs.CMPCTL.bit.LOADBMODE = CC_CTR_ZERO; // load on CTR=Zero

    EPwm2Regs.AQCTLA.bit.CAU = AQ_SET; // set actions for EPWM2A
    EPwm2Regs.AQCTLA.bit.CAD = AQ_CLEAR;

//    EPwm2Regs.AQCTLB.bit.CBU = AQ_SET; // set actions for EPWM1A
//    EPwm2Regs.AQCTLB.bit.CBD = AQ_CLEAR;
//    EPwm2Regs.AQCTLB.bit.CBU = AQ_CLEAR; // set actions for EPWM1A
//    EPwm2Regs.AQCTLB.bit.CBD = AQ_SET;

   // EPwm2Regs.DBCTL.bit.IN_MODE = DBA_RED_DBB_FED;

    EPwm2Regs.DBCTL.bit.OUT_MODE = DB_FULL_ENABLE; // enable Dead-band module
    EPwm2Regs.DBCTL.bit.POLSEL = DB_ACTV_HIC; // Active Hi complementary
    EPwm2Regs.DBFED = DeadTime; // FED = 50 TBCLKs
    EPwm2Regs.DBRED = DeadTime; // RED = 50 TBCLKs
    // EPWM Module 3 config
    EPwm3Regs.TBPRD = m_PRD; // Period = 1600 TBCLK counts
    EPwm3Regs.TBPHS.half.TBPHS = 0; // Set Phase register to zero
    EPwm3Regs.TBCTL.bit.CTRMODE = TB_COUNT_UPDOWN; // Symmetrical mode
    EPwm3Regs.TBCTL.bit.PHSEN = TB_ENABLE; // Slave module
    EPwm3Regs.TBCTL.bit.PRDLD = TB_SHADOW;
    EPwm3Regs.TBCTL.bit.SYNCOSEL = TB_SYNC_IN; // sync flow-through
    EPwm3Regs.TBCTL.bit.CLKDIV = TB_DIV2; // 2分频
    EPwm3Regs.TBCTL.bit.HSPCLKDIV = TB_DIV2; // 2分频

    EPwm3Regs.CMPCTL.bit.SHDWAMODE = CC_SHADOW;
    EPwm3Regs.CMPCTL.bit.SHDWBMODE = CC_SHADOW;
    EPwm3Regs.CMPCTL.bit.LOADAMODE = CC_CTR_ZERO; // load on CTR=Zero
    EPwm3Regs.CMPCTL.bit.LOADBMODE = CC_CTR_ZERO; // load on CTR=Zero

    EPwm3Regs.AQCTLA.bit.CAU = AQ_SET; // set actions for EPWM3A
    EPwm3Regs.AQCTLA.bit.CAD = AQ_CLEAR;

//    EPwm3Regs.AQCTLB.bit.CBU = AQ_SET; // set actions for EPWM1A
//    EPwm3Regs.AQCTLB.bit.CBD = AQ_CLEAR;

//    EPwm3Regs.AQCTLB.bit.CBU = AQ_CLEAR; // set actions for EPWM1A
//    EPwm3Regs.AQCTLB.bit.CBD = AQ_SET;

  //  EPwm3Regs.DBCTL.bit.IN_MODE = DBA_RED_DBB_FED;

    EPwm3Regs.DBCTL.bit.OUT_MODE = DB_FULL_ENABLE; // enable Dead-band module
    EPwm3Regs.DBCTL.bit.POLSEL = DB_ACTV_HIC; // Active Hi complementary
    EPwm3Regs.DBFED = DeadTime; // FED = 50 TBCLKs
    EPwm3Regs.DBRED = DeadTime; // RED = 50 TBCLKs
    // Run Time (Note: Example execution of one run-time instant)
    //=========================================================
    EPwm1Regs.CMPA.half.CMPA = m_PRD >> 1; // adjust duty for output EPWM1A
    EPwm2Regs.CMPA.half.CMPA = m_PRD >> 1; // adjust duty for output EPWM2A
    EPwm3Regs.CMPA.half.CMPA = m_PRD >> 1; // adjust duty for output EPWM3A


    ///
    EPwm1Regs.ETSEL.bit.SOCAEN = 1;
    EPwm1Regs.ETSEL.bit.SOCASEL = ET_CTR_PRD;
    EPwm1Regs.ETPS.bit.SOCAPRD = ET_1ST;

    ///
//    EPwm2Regs.ETSEL.bit.SOCAEN = 1;
//    EPwm2Regs.ETSEL.bit.SOCASEL = ET_CTR_PRD;
//    EPwm2Regs.ETPS.bit.SOCAPRD = ET_1ST;
    ///
//    EPwm3Regs.ETSEL.bit.SOCAEN = 1;
//    EPwm3Regs.ETSEL.bit.SOCASEL = ET_CTR_PRD;
//    EPwm3Regs.ETPS.bit.SOCAPRD = ET_1ST;


}

/***********************************************************************
* 函 数 名  : DisablePWM()
* 功能描述 : 禁止PWM输出
* 输入        : void
* 返回        ：  boolean 设定成功 返回1
* 函数说明  : 通过禁止比较输出禁止PWM
***********************************************************************/
boolean DisablePWM(void)
{
//    //强制低
//    EPwm1Regs.AQCSFRC.bit.CSFA = 1;  // 01: Force continuous low on output A
//    EPwm1Regs.AQCSFRC.bit.CSFB = 2;  // 01: Force continuous low on output B
//
// //   EPwm1Regs.DBCTL.bit.OUT_MODE = DB_DISABLE; // enable Dead-band module
//
//    // 强制 ePWM2 的 A 和 B 输出为低电平
//    EPwm2Regs.AQCSFRC.bit.CSFA = 1;
//    EPwm2Regs.AQCSFRC.bit.CSFB = 2;
//
//    // 强制 ePWM3 的 A 和 B 输出为低电平
//    EPwm3Regs.AQCSFRC.bit.CSFA = 1;
//    EPwm3Regs.AQCSFRC.bit.CSFB = 2;
    EALLOW;
    EPwm1Regs.TZFRC.bit.OST = 1;  // 01: Force continuous low on output A
    EPwm2Regs.TZFRC.bit.OST = 1;  // 01: Force continuous low on output A
    EPwm3Regs.TZFRC.bit.OST = 1;  // 01: Force continuous low on output A
    EDIS;
    return TRUE;
}


/***********************************************************************
* 函 数 名  : EnablePWM()
* 功能描述 : 使能PWM输出
* 输入        : void
* 返回        ：  boolean 设定成功 返回1
* 函数说明  : 通过使能比较逻辑驱动使能PWM输出
***********************************************************************/

boolean EnablePWM(void)
{
//    //强制低
//    EPwm1Regs.AQCSFRC.bit.CSFA = 0;  // 01: Force continuous low on output A
//    EPwm1Regs.AQCSFRC.bit.CSFB = 0;  // 01: Force continuous low on output B
//
// //   EPwm1Regs.DBCTL.bit.OUT_MODE = DB_FULL_ENABLE; // enable Dead-band module
//
//    // 强制 ePWM2 的 A 和 B 输出为低电平
//    EPwm2Regs.AQCSFRC.bit.CSFA = 0;
//    EPwm2Regs.AQCSFRC.bit.CSFB = 0;
//
//    // 强制 ePWM3 的 A 和 B 输出为低电平
//    EPwm3Regs.AQCSFRC.bit.CSFA = 0;
//    EPwm3Regs.AQCSFRC.bit.CSFB = 0;

    EALLOW;
    EPwm1Regs.TZCLR.bit.OST = 1;
    EPwm2Regs.TZCLR.bit.OST = 1;
    EPwm3Regs.TZCLR.bit.OST = 1;
    EDIS;

    return TRUE;
}


/***********************************************************************
* 函 数 名: UpdatePWM_Duty()
*
* 功能描述: PWM占空比更新函数
*
* 输入参数1：uint16 CompValue1 比较值1
*
* 输入参数2：uint16 CompValue2 比较值2
*
* 输入参数3：uint16 CompValue3 比较值3
*
* 输出参数： boolean 设定成功返回TRUE
*
* 函数说明:
***********************************************************************/
boolean UpdatePWM_Duty(volatile uint16 CompValue1 , volatile uint16 CompValue2 , volatile uint16 CompValue3)
{

    EPwm1Regs.CMPA.half.CMPA = CompValue1; // adjust duty for output EPWM1A
 //   EPwm1Regs.CMPB = CompValue1; // adjust duty for output EPWM1A
    EPwm2Regs.CMPA.half.CMPA = CompValue2; // adjust duty for output EPWM2A
 //   EPwm2Regs.CMPB = CompValue2; // adjust duty for output EPWM1A
    EPwm3Regs.CMPA.half.CMPA = CompValue3; // adjust duty for output EPWM3A
 //   EPwm3Regs.CMPB = CompValue3; // adjust duty for output EPWM1A

    return TRUE;
}


