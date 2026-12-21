//***************************************************************************
//版权所有（C）All rights reserved.
//***************************************************************************
//   文件名: Resolver.c

// 文件版本: 1.1

// 文件描述: 计算从旋变读取的位置和速度信号

//***************************************************************************
//----------------------------------版本记录---------------------------------
// 1.0--LYF-2020.09.18--初始发布
// 1.1--LYF-2020.10.12--移除读取位置函数，更新函数注释
//***************************************************************************
#include "Resolver.h"
#include "GlobalVarible.h"

/***********************************************************************
* 函 数 名  : InitRslvr()
* 功能描述 : 初始化AD2S1210芯片设置
* 输入       : 无
* 返回       ：函数执行状态标志，无符号字符型变量
*       TRUE(1)：表示函数执行成功
*       FALSE(0)：表示函数执行失败
* 函数说明  : 此函数配置ADC工作在单排序器模式，时钟频率为12.5MHz
*         排序器使用PWM下溢触发转换，转换结束后触发ADC中断
***********************************************************************/
void InitRslvr(void)
{
  //  Uint16 controlReg;

    RESOLVER_RES_L;    // 拉低RESET信号，复位使能
    RESOLVER_SAMPLE_H;       // 拉高SAMPLE信号
    DELAY_US(1000);
    RESOLVER_RES_H;      // 拉高RESET信号，退出复位
    DELAY_US(2000);
    RESOLVER_SAMPLE_L;     // 拉低SAMPLE信号
    DELAY_US(1000);
    RESOLVER_SAMPLE_H;       // 拉高SAMPLE信号

    RESOLVER_WR_H;       // WR/FSYNC信号，初始时拉高
    DELAY_US(1000);
    RESOLVER_A0_H;     // A0 A1拉高 配置模式
    RESOLVER_A1_H;     //
    DELAY_US(1000);

    AD2S1210_WriteRegister(AD2S1210_REG_CONTROL, 0x7A);
    DELAY_US(100);
    AD2S1210_WriteRegister(AD2S1210_REG_EXFC, 0x28);
    DELAY_US(100);

    McbspaRegs.XCR1.bit.XWDLEN1 = 0x02; // 字长=16位(101b)
    McbspaRegs.RCR1.bit.RWDLEN1 = 0x02; // 字长=16位

    RESOLVER_A0_L;     // A0 A1拉低 配置模式
    RESOLVER_A1_L;     //
    DELAY_US(100);
 //   AD2S1210_WriteRegister(AD2S1210_REG_CONTROL, controlReg);
 //   DELAY_US(100);


}

/***********************************************************************
* 函 数 名  : ReadRslvr_Angle()
* 功能描述 : 读取AD2S1210计算的旋变角度值
* 输入       : angle：需要读取的角度变量地址，数据类型为16位有符号整型
* 返回       ：函数执行状态标志，无符号整型变量
*       TRUE(1)：表示函数执行成功
*       FALSE(0)：表示函数执行失败
* 函数说明  : 此函数实现AD2S1210普通模式下读取角度值
***********************************************************************/
//uint16 ReadRslvr_Angle(sint16 *angle)
//{
//    uint16 data_temp, fault_temp, status = 1;
//    GpioDataRegs.GPBCLEAR.bit.GPIOB0 = 1;    //SAMPLE信号拉低，更新寄存器
//    DELAY_US(1);
//    GpioDataRegs.GPFCLEAR.bit.GPIOF3 = 1;    //同步帧信号(WR/FSYNC)拉低
//
//    //读取位置信息
//    status = status & TransSPIA_Char(0x1111);    //发送16位伪数据来启动SPI传输
//    DELAY_US(8);
//    status = status & RecvSPIA_Char(&data_temp);    //接收高16位角度数据
//
//    //读取故障信息
//    status = status & TransSPIA_Char(0x1111);    //发送16位伪数据来启动SPI传输
//    DELAY_US(8);
//    while(SpiaRegs.SPISTS.bit.INT_FLAG == 0){}    //等待SPI接收数据
//    status = status & RecvSPIA_Char(&fault_temp);    //接收高16位角度数据
//    DELAY_US(1);
//
//    GpioDataRegs.GPFSET.bit.GPIOF3 = 1;    //同步帧信号(WR/FSYNC)拉高，结束传输
//    GpioDataRegs.GPBSET.bit.GPIOB0 = 1;     //SAMPLE信号拉高，便于下次更新
//
//    SpiaRegs.SPICCR.bit.SPISWRESET = 1;    //SPI准备发送或接收下一字
//    *angle = ((sint16)(data_temp >> 2) - 8192) << 2;     //将16位无符号整型（0-65535对应0-360度）角度值读出
//
////    *angle = (sint16)(data_temp >> 2);     //将16位无符号整型（0-65535对应0-360度）角度值读出
////    *fault = fault_temp;
//    return (fault_temp >> 8);
//}

/***********************************************************************
* 函 数 名  : GetRslvr_Fault()
* 功能描述 : 读取AD2S1210的故障信号
* 输入       : uint16 *fault：需要读取的故障变量地址
* 返回       ：函数执行状态标志，无符号整型变量
*       TRUE(1)：表示函数执行成功
*       FALSE(0)：表示函数执行失败
* 函数说明  : 此函数实现AD2S1210配置模式下读取并清除故障信号
***********************************************************************/
//uint16 GetRslvr_Fault(uint16 *fault)
//{
//    uint16 i;
//    uint16 fault_temp, status = 1;
//
//    GpioDataRegs.GPBSET.bit.GPIOB1 = 1;  //A0 A1拉高 配置模式
//    GpioDataRegs.GPBSET.bit.GPIOB2 = 1;  //
//
//    DELAY_US(10);
//
//    SpiaRegs.SPICCR.bit.SPICHAR = 0x7;    //SPI传输字长设置为8
//    GpioDataRegs.GPBCLEAR.bit.GPIOB0 = 1;    //SAMPLE信号拉低
//    DELAY_US(1);
////    for(i = 0; i < 5; i++){}    //延时34ns
//    GpioDataRegs.GPBSET.bit.GPIOB0 = 1;    //SAMPLE信号拉高
////    for(i = 0; i < 5; i++){}    //延时34ns
//    DELAY_US(1);
//
//    GpioDataRegs.GPFCLEAR.bit.GPIOF3 = 1;    //同步帧信号(WR/FSYNC)拉低
//    for(i = 0; i < 2; i++){}    //延时13ns
////    DELAY_US(1);
//    status = status & TransSPIA_Char(0xFF00);    //发送故障寄存器地址
////    while(SpiaRegs.SPISTS.bit.INT_FLAG == 0){}    //等待SPI接收数据
//    DELAY_US(6);
//    status = status & RecvSPIA_Char(&fault_temp);    //接收8位故障数据
//    for(i = 0; i < 2; i++){}    //延时13ns
////    DELAY_US(1);
//    GpioDataRegs.GPFSET.bit.GPIOF3 = 1;    //同步帧信号(WR/FSYNC)拉高，结束传输
////    for(i = 0; i < 2; i++){}    //延时13ns
//    DELAY_US(1);
//
//    GpioDataRegs.GPFCLEAR.bit.GPIOF3 = 1;    //同步帧信号(WR/FSYNC)拉低
//    for(i = 0; i < 2; i++){}    //延时13ns
////    DELAY_US(1);
//    status = status & TransSPIA_Char(0xFF00);    //发送故障寄存器地址
////    while(SpiaRegs.SPISTS.bit.INT_FLAG == 0){}    //等待SPI接收数据
//    DELAY_US(6);
//    status = status & RecvSPIA_Char(&fault_temp);    //接收8位故障数据
//    for(i = 0; i < 2; i++){}    //延时13ns
////    DELAY_US(1);
//    GpioDataRegs.GPFSET.bit.GPIOF3 = 1;    //同步帧信号(WR/FSYNC)拉高，结束传输
////    for(i = 0; i < 2; i++){}    //延时13ns
//    DELAY_US(1);
//
//    GpioDataRegs.GPBCLEAR.bit.GPIOB0 = 1;    //SAMPLE信号拉低
////    for(i = 0; i < 2; i++){}    //延时13ns
//    DELAY_US(1);
//    GpioDataRegs.GPBSET.bit.GPIOB0 = 1;     //SAMPLE信号拉高，便于下次更新
//
//
//    GpioDataRegs.GPBCLEAR.bit.GPIOB1 = 1;  //A0 A1拉低 普通模式
//    GpioDataRegs.GPBCLEAR.bit.GPIOB2 = 1;  //
//    DELAY_US(10);
//
//    DINT;
//    SpiaRegs.SPICCR.bit.SPICHAR = 0xF;    //SPI传输字长恢复为16
//    SpiaRegs.SPICCR.bit.SPISWRESET = 1;    //SPI准备发送或接收下一字
//    *fault = fault_temp;
//    EINT;
//
//    return status;
//}



/***********************************************************************
* 函 数 名: Calc_Speed()
*
* 功能描述: 根据位置计算速度函数
*
* 输入参数1: RESOLVER_STRUCT *p    旋变结构体变量地址
*
* 返回值:    无
*
* 函数说明:  此函数通过读取旋变解算位置，使用滑动平均计算旋转速度，速度值为Q5
***********************************************************************/
//void Calc_Speed(RESOLVER_STRUCT *p)
//{
//    sint16 m_ctr;
//    sint32 m_speedsum = 0;
//    p->speed = (sint16)(p->theta - p->theta_old);
//    p->speed = p->speed * 73;    //speed（rpm）= Δtheta/65536/4*10k*60 << 5
//    p->speed_filter[p->speed_ctr] = p->speed;
//    p->speed_ctr ++;
//    if(p->speed_ctr > 127)
//    {
//        p->speed_ctr = 0;
//    }
//    for(m_ctr = 0;m_ctr < 128; m_ctr ++)
//    {
//        m_speedsum += p->speed_filter[m_ctr];
//    }
//    p->speed = (sint16)(m_speedsum >> 7);
//    p->theta_old = p->theta;
//}


/***********************************************************************
* 函 数 名: Calc_Angle()
*
* 功能描述: 根据旋变读取位置计算电角度值
*
* 输入参数1: RESOLVER_STRUCT *p    旋变结构体变量地址
*
* 返回值:    无
*
* 函数说明:  此函数通过读取旋变解算位置来与初始位置作差来计算当前相对于零点的位置，
*         由于电机为4对极，左移2位转换为电角度
***********************************************************************/
void Calc_Angle(RESOLVER_STRUCT *p)
{
    p->theta_m = - (p->theta_read + p->theta_init);
 //   p->theta_m = (p->theta_read - p->theta_init);
    p->theta = p->theta_m << 1;
}

// AD2S1210写寄存器函数
void AD2S1210_WriteRegister(Uint16 regAddr, Uint16 data)
{
    Uint16 txData;

    // AD2S1210写操作: 发送寄存器地址(bit15=0表示写)
    //txData = regAddr << 8;
    txData = regAddr;

    // 拉低片选(FSX)
    McbspaRegs.PCR.bit.FSXP = 0;  // FSX低电平有效

    RESOLVER_WR_L;
    DELAY_US(1);
    // 发送写命令和寄存器地址
    McBSP_SPI_SendData(txData);
    RESOLVER_WR_H;
    DELAY_US(1);
    RESOLVER_WR_L;
    DELAY_US(1);
    // 发送要写入的数据
    McBSP_SPI_SendData(data);
    RESOLVER_WR_H;

    // 拉高片选
    McbspaRegs.PCR.bit.FSXP = 1;  // FSX高电平
}

// AD2S1210读寄存器函数
Uint16 AD2S1210_ReadPos(Uint16 regAddr)
{
    Uint16 txData, rxData;
    Uint16 data_temp = 0;
    // AD2S1210读操作: 发送寄存器地址(bit15=1表示读)
   // txData = 0x8000 | (regAddr << 8);
   // txData = regAddr << 8;
    txData = regAddr;

    // 拉低片选(FSX)
    McbspaRegs.PCR.bit.FSXP = 0;  // FSX低电平有效
    RESOLVER_SAMPLE_L;
    DELAY_US(1);
    RESOLVER_WR_L;

  //  McBSP_SPI_SendData(txData);
  //  DELAY_US(6);
    data_temp = McBSP_SPI_SendData(txData);
    // 发送读命令
    rxData = ((sint16)(data_temp >> 2) - 8192) << 2;

    RESOLVER_WR_H;
    RESOLVER_SAMPLE_H;

    // 发送虚拟数据读取寄存器值
//    rxData = McBSP_SPI_SendData(txData);
//    RESOLVER_WR_H;
    // 拉高片选
    McbspaRegs.PCR.bit.FSXP = 1;  // FSX高电平

    return rxData;
}

// AD2S1210读寄存器函数
Uint16 AD2S1210_ReadReg(Uint16 regAddr)
{
    Uint16 txData, rxData;
    McbspaRegs.XCR1.bit.XWDLEN1 = 0x0; // 字长=8位(101b)
    McbspaRegs.RCR1.bit.RWDLEN1 = 0x0; // 字长=8位
    RESOLVER_A0_H;     // A0 A1拉低 配置模式
    RESOLVER_A1_H;     //
    DELAY_US(1);
    // AD2S1210读操作: 发送寄存器地址(bit15=1表示读)
   // txData = 0x8000 | (regAddr << 8);
   // txData = regAddr << 8;
    txData = regAddr;

    // 拉低片选(FSX)
    McbspaRegs.PCR.bit.FSXP = 0;  // FSX低电平有效

    RESOLVER_WR_L;
    // 发送读命令
    rxData = McBSP_SPI_SendData(txData);

    RESOLVER_WR_H;
    DELAY_US(1);
//    RESOLVER_SAMPLE_H;
    RESOLVER_WR_L;
    // 发送虚拟数据读取寄存器值
    rxData = McBSP_SPI_SendData(txData);
    RESOLVER_WR_H;
    // 拉高片选
    McbspaRegs.PCR.bit.FSXP = 1;  // FSX高电平

    RESOLVER_A0_L;     // A0 A1拉低 配置模式
    RESOLVER_A1_L;     //
    McbspaRegs.XCR1.bit.XWDLEN1 = 0x02; // 字长=16位(101b)
    McbspaRegs.RCR1.bit.RWDLEN1 = 0x02; // 字长=16位

    return rxData;
}


