//***************************************************************************
// 重庆大学电气工程学院 版权所有（C）All rights reserved.
//***************************************************************************
//   文件名: ADC.h

// 文件版本: 1.3

// 文件描述: 斜坡处理函数（包含16位、32位）

//***************************************************************************
//----------------------------------版本记录---------------------------------
// 1.0--LYF-2020.08.14--初始发布
// 1.1--LYF-2020.08.20--更改文件名为Sensorless_ADC.h，变更接口后的电流采样函数声明
// 1.2--LYF-2020.09.08--更改文件名为ADC.h，更改函数声明
// 1.3--LYF-2020.10.12--更新函数注释
//***************************************************************************
#ifndef BSW_DRIVER_ADC_H_
#define BSW_DRIVER_ADC_H_
#include "DSP2833x_Device.h"     // DSP2833x 头文件
#include "Platform_Types.h"    //需用到此文件中的变量类型定义
#include "DSP2833x_Adc.h"    //需用到此文件中的寄存器结构体定义
#include "DSP2833x_Examples.h"    //需用到此文件中的延时函数

/*-----------------------------------------------------------------------------
定义ADC采样需要的宏定义
-----------------------------------------------------------------------------*/
#define ADC_usDELAY     8000L
#define ADC_usDELAY2    20L

/*-----------------------------------------------------------------------------
定义ADC采样的结构体类型
-----------------------------------------------------------------------------*/
typedef struct ADCSAMPLE_STRUCT_DEF{
//    ADC_SAMPLE_TYPE_ENUM e_ADCSampModel : 2;
    sint16 IaRead;           // 参数：A相电流ADC读取值 (Q13)
    sint16 IaMeasOffset;     // 参数：A相电流Ia偏差 (Q13)
    sint16 IaMeas;           // 输出：A相电流Ia测量值 (Q13)
    sint16 IbRead;           // 参数：B相电流ADC读取值 (Q13)
    sint16 IbMeasOffset;     // 参数：B相电流ADC读取值(Q15)
    sint16 IbMeas;           // 输出：B相电流Ib测量值 (Q15)
    sint16 IcRead;           // 参数：C相电流ADC读取值(Q13)
    sint16 IcMeasOffset;     // 参数：C相电流Ic偏差 (Q15)
    sint16 IcMeas;           // 输出：C相电流Ic测量值 (Q15)

    sint16 VdcRead;          // 参数：母线电压ADC读取值 (Q13)
    sint16 VdcMeasOffset;    // 参数：母线电压Vdc偏差 (Q15)
    sint16 VdcMeas;          // 输出：母线电压Vdc测量值 (Q15)

    sint16 V28Read;          // 参数：母线电压ADC读取值 (Q13)
    sint16 V28MeasOffset;    // 参数：母线电压Vdc偏差 (Q15)
    sint16 V28Meas;          // 输出：母线电压Vdc测量值 (Q15)

    sint16 TmptRead;         // 参数：温度ADC读取值 (Q13)
    sint16 TmptMeasOffset;   // 参数：温度Tmpt偏差 (Q15)
    sint16 TmptMeas;         // 输出：温度Tmpt测量值 (Q15)

    sint16 ImRead;           // 参数：母线电流ADC读取值 (Q13)
    sint16 ImMeasOffset;     // 参数：C相电流Ic偏差 (Q15)
    sint16 ImMeas;           // 输出：C相电流Ic测量值 (Q15)
    sint16 ADC_PTSHRead;
    sint16 ADC_M_PTSHRead;
    sint16 ADC_12VFRead;           // 参数：母线电流ADC读取值 (Q13)
    sint16 ADC_12VRead;           // 参数：母线电流ADC读取值 (Q13)
    sint16 ADC_270vRead;
    sint16 ADC_5VRead;
    sint16 ADC_33VRead;
    sint16 ADC_18VRead;
    sint16 ADC_2VRead;
    sint16 ADC_1VRead;
} ADCSAMPLE_STRUCT;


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
boolean InitADC3(void);

void GetADC_IsSampVal(ADCSAMPLE_STRUCT *p);


#endif /* BSW_DRIVER_SENSORLESS_ADC_H_ */
