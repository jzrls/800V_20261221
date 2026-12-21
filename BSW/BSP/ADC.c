//***************************************************************************
// 重庆大学电气工程学院 版权所有（C）All rights reserved.
//***************************************************************************
//   文件名: ADC.c

// 文件版本: 1.4

// 文件描述: DSP2812底层ADC模块初始化函数及电流电压采样函数源文件

//***************************************************************************
//----------------------------------版本记录---------------------------------
// 1.0--LYF-2020.08.14--初始发布
// 1.1--LYF-2020.08.20--更改文件名为Sensorless_ADC.c，将变更接口后的电流采样函数移到此文件
// 1.2--LYF-2020.09.08--更改文件名为ADC.c，更改ADC采样模式为PWM下溢触发采样，使能ADC中断
// 1.3--ZGY-2020.10.09--将不同驱动器的ADC初始化分类
//*                     InitADC2对应三菱驱动器
//*                     InitADC3对应嘉尚DR50A驱动器
// 1.4--LYF-2020.10.12--更新函数注释格式
//***************************************************************************
#include <ADC.h>     // ADC头文件
#include "GlobalVarible.h"

/***********************************************************************
* 函 数 名: InitADC3()
*
* 功能描述: 上海嘉尚DR50A驱动对应初始化ADC模块
*
* 输入参数: 无
*
* 返回值:    boolean  TRUE(1)：表示函数执行成功
*                   FALSE(0)：表示函数执行失败
*
* 函数说明:  此函数配置ADC工作在单排序器模式，时钟频率为12.5MHz
*         排序器1使用PWM下溢触发转换，转换结束后触发ADC中断
***********************************************************************/
boolean InitADC3(void)
{
    AdcRegs.ADCTRL1.bit.RESET = 1;    // 复位ADC模块
    asm(" NOP ");    // 汇编指令，空指令延迟
    asm(" NOP ");

    /*ADC基础配置，采用单排序器顺序采样模式*/
    AdcRegs.ADCTRL1.bit.SUSMOD = 0x3;            // 仿真挂起模式3：仿真挂起时，排序器和其他逻辑立即停止
    AdcRegs.ADCTRL1.bit.CPS = 0;                 // 设置预分频系数为1
    AdcRegs.ADCTRL3.bit.ADCCLKPS = 3;            // 设置ADC时钟为12.5MHz，ADCLK=HSPCLK/(2*ADCLKPS*(CPS+1))
    AdcRegs.ADCTRL1.bit.ACQ_PS = 15;             // 采样窗 设置为4个ADCLK，ACQ_PS+1个 ADCLK 周期数
    AdcRegs.ADCTRL1.bit.CONT_RUN = 0;            // 设置为非连续运行模式，需手动清除信号
    AdcRegs.ADCTRL1.bit.SEQ_CASC = 1;            // 设置为级联排序器模式
    AdcRegs.ADCTRL3.bit.SMODE_SEL = 0;           // 设置为顺序采样模式

    /*排序器1配置，采用PWM触发转换，使能中断*/
    AdcRegs.ADCTRL2.bit.EPWM_SOCA_SEQ1 = 1;        // 允许EVA通过触发信号启动SEQ1
//    AdcRegs.ADCTRL2.bit.INT_ENA_SEQ1 = 0;      // 禁止SEQ1中断
    AdcRegs.ADCTRL2.bit.INT_ENA_SEQ1 = 1;        // 使能SEQ1中断
    AdcRegs.ADCTRL2.bit.RST_SEQ1 = 1;            // 复位排序器1为预触发状态
    AdcRegs.ADCST.bit.INT_SEQ1_CLR = 1;          // 清除SEQ1的中断标志
    AdcRegs.ADCTRL2.bit.INT_MOD_SEQ1 = 0;        // 每个SEQ1序列转换结束时，置位SEQ1的中断标志位

    /*根据硬件连接确定采样顺序*/
    AdcRegs.ADCMAXCONV.bit.MAX_CONV1 = 15;      // 最大转换数为2
    AdcRegs.ADCCHSELSEQ1.bit.CONV00 = 0;         // ADCINA1（IM）
    AdcRegs.ADCCHSELSEQ1.bit.CONV01 = 1;         // ADCINA1（IA）
    AdcRegs.ADCCHSELSEQ1.bit.CONV02 = 2;         // ADCINA2（IC）
    AdcRegs.ADCCHSELSEQ1.bit.CONV03 = 3;         // ADCINA2（PTSH）
    AdcRegs.ADCCHSELSEQ2.bit.CONV04 = 4;         // ADCINA2（IC）
    AdcRegs.ADCCHSELSEQ2.bit.CONV05 = 5;         // ADCINA2（IC）
    AdcRegs.ADCCHSELSEQ2.bit.CONV06 = 6;         // ADCINA2（IC）
    AdcRegs.ADCCHSELSEQ2.bit.CONV07 = 7;         // ADCINA2（IC）
    AdcRegs.ADCCHSELSEQ3.bit.CONV08 = 8;         // ADCINA2（IC）
    AdcRegs.ADCCHSELSEQ3.bit.CONV09 = 9;         // ADCINA2（IC）
    AdcRegs.ADCCHSELSEQ3.bit.CONV10 = 10;         // ADCINA2（IC）
    AdcRegs.ADCCHSELSEQ3.bit.CONV11 = 11;         // ADCINA2（IC）
    AdcRegs.ADCCHSELSEQ4.bit.CONV12 = 12;         // ADCINA2（IC）
    AdcRegs.ADCCHSELSEQ4.bit.CONV13 = 13;         // ADCINA2（IC）
    AdcRegs.ADCCHSELSEQ4.bit.CONV14 = 14;         // ADCINA2（IC）
    AdcRegs.ADCCHSELSEQ4.bit.CONV15 = 15;         // ADCINA2（IC）

 //   EvaRegs.GPTCONA.bit.T1TOADC = 1;             // 使能EVA定时器1下溢触发ADC采样
    /*ADC上电*/
    AdcRegs.ADCTRL1.bit.rsvd1 = 8;
    AdcRegs.ADCTRL3.bit.ADCBGRFDN = 0x3;         // 带隙和参考电路上电
    DELAY_US(ADC_usDELAY);                       // 在ADC的其余电路上电前延时8ms（手册要求）
    AdcRegs.ADCTRL3.bit.ADCPWDN = 1;             // ADC模拟电路上电
    DELAY_US(ADC_usDELAY2);                      // 第一次ADC转换开始前延迟20us（手册要求）
    return TRUE;
}


/***********************************************************************
* 函 数 名: GetADC_IsSampVal()
*
* 功能描述: 读取ADC采样得到的三相电流对应的电压采样值
*
* 输入参数1: ADCSAMPLE_STRUCT *p    ADC采样的结构体变量地址
*
* 返回值:    无
*
* 函数说明:  此函数直接读取ADC结果寄存器。只将12位采样结果右移到低十二位，不进行IQ格式转化
***********************************************************************/
void GetADC_IsSampVal(ADCSAMPLE_STRUCT *p)
{

 //   p->ADC_18VRead =   (AdcRegs.ADCRESULT0 >> 4);     //
   // p->ADC_33VRead =   (AdcRegs.ADCRESULT1 >> 4);
   // p->ADC_5VRead  =   (AdcRegs.ADCRESULT2 >> 4);
    p->ImRead           =   (AdcRegs.ADCRESULT3 >> 4);
    p->IaRead           =   (AdcRegs.ADCRESULT0 >> 4);
    p->IcRead           =   (AdcRegs.ADCRESULT4 >> 4);
    p->ADC_270vRead     =   (AdcRegs.ADCRESULT2 >> 4);
    p->TmptRead         =   (AdcRegs.ADCRESULT1 >> 4);
//    p->ADC_1VRead =    (AdcRegs.ADCRESULT15 >> 4);     //
//    p->ADC_2VRead=     (AdcRegs.ADCRESULT14 >> 4);

//    p->IaRead      =   (2048);
//    p->IcRead      =   (2048);

}

