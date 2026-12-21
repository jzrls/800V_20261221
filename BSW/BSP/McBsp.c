//***************************************************************************
// WXL 版权所有（C）All rights reserved.
//***************************************************************************
//  文件名: McBsp.c

// 文件版本: 1.0

// 文件描述:

//***************************************************************************
//----------------------------------版本记录---------------------------------
//***************************************************************************

//**********************************************************************
//*                        注释                                        *
//*
//**********************************************************************

#include <McBsp.h>
#include "GlobalVarible.h"
// McBSP SPI主模式初始化函数
void McBSP_SPI_Master_Init(void)
{
    // 步骤1: 复位发射器和接收器
    McbspaRegs.SPCR2.bit.XRST = 0;    // 复位发射器
    McbspaRegs.SPCR1.bit.RRST = 0;    // 复位接收器

    // 步骤2: 复位采样率发生器
    McbspaRegs.SPCR2.bit.GRST = 0;

    // 步骤3: 配置McBSP为SPI主模式

    // PCR配置 - 引脚功能控制寄存器
    McbspaRegs.PCR.bit.CLKXM = 1;      // CLKX作为输出(主模式)
    McbspaRegs.PCR.bit.CLKRM = 0;      // CLKR作为输入
    McbspaRegs.PCR.bit.FSXM = 1;       // FSX作为输出(用作SPI片选)
    McbspaRegs.PCR.bit.FSRM = 0;       // FSR作为输入
    McbspaRegs.PCR.bit.CLKXP = 0;      // CLKX上升沿有效(极性=0)
    McbspaRegs.PCR.bit.CLKRP = 0;      // CLKR上升沿采样(极性=0)
    McbspaRegs.PCR.bit.FSXP = 0;       // FSX低电平有效(片选)

    // SPCR配置 - 串口控制寄存器
    McbspaRegs.SPCR1.bit.CLKSTP = 0x2; // 时钟停止模式，无延迟
    McbspaRegs.SPCR1.bit.DLB = 0;      // 禁用数字回环

    // 配置为SPI模式，禁用接收中断
    McbspaRegs.SPCR1.bit.RINTM = 0;    // 接收中断模式
    McbspaRegs.SPCR1.bit.RSYNCERR = 0;
    McbspaRegs.SPCR1.bit.RFULL = 0;
    McbspaRegs.SPCR1.bit.RRDY = 0;

    // 发射配置
    McbspaRegs.SPCR2.bit.XINTM = 0;    // 发射中断模式
    McbspaRegs.SPCR2.bit.XSYNCERR = 0;
    McbspaRegs.SPCR2.bit.XEMPTY = 0;
    McbspaRegs.SPCR2.bit.XRDY = 0;
    McbspaRegs.SPCR2.bit.FREE = 1;     // 自由运行模式
    McbspaRegs.SPCR2.bit.SOFT = 1;     // 软件模式

    // XCR配置 - 发射控制寄存器
    McbspaRegs.XCR1.bit.XFRLEN1 = 0;   // 帧长度=1个字
    McbspaRegs.XCR1.bit.XWDLEN1 = 0x0; // 字长=8位(101b)
    McbspaRegs.XCR2.bit.XPHASE = 0;    // 单相帧
    McbspaRegs.XCR2.bit.XFRLEN2 = 0;
    McbspaRegs.XCR2.bit.XWDLEN2 = 0;
    McbspaRegs.XCR2.bit.XCOMPAND = 0;  // 无压缩扩展
    McbspaRegs.XCR2.bit.XFIG = 0;      // 忽略意外的帧同步

    // RCR配置 - 接收控制寄存器
    McbspaRegs.RCR1.bit.RFRLEN1 = 0;   // 帧长度=1个字
    McbspaRegs.RCR1.bit.RWDLEN1 = 0x0; // 字长=8位
    McbspaRegs.RCR2.bit.RPHASE = 0;    // 单相帧
    McbspaRegs.RCR2.bit.RFRLEN2 = 0;
    McbspaRegs.RCR2.bit.RWDLEN2 = 0;
    McbspaRegs.RCR2.bit.RCOMPAND = 0;  // 无压缩扩展
    McbspaRegs.RCR2.bit.RFIG = 0;      // 忽略意外的帧同步

    // 采样率发生器配置
    // 假设SYSCLKOUT = 150MHz，需要生成1MHz SPI时钟
    // CLKGDV = (SYSCLKOUT / (2 * SPICLK)) - 1
    // 这里设置为74，得到约1MHz时钟 (150MHz / (2 * 75) = 1MHz)
   // McbspaRegs.SRGR1.bit.CLKGDV = 74;
    McbspaRegs.SRGR1.bit.CLKGDV = 15;

    // 帧同步发生器配置
    McbspaRegs.SRGR2.bit.FPER = 0;     // 帧周期=1个字
    McbspaRegs.SRGR1.bit.FWID = 0;     // 帧宽度=1位

    // 步骤4: 使能采样率发生器
    McbspaRegs.SPCR2.bit.GRST = 1;

    // 等待稳定
    DELAY_US(10);

    // 步骤5: 使能发射器和接收器
    McbspaRegs.SPCR2.bit.XRST = 1;
    McbspaRegs.SPCR1.bit.RRST = 1;

    // 等待稳定
    DELAY_US(10);

    // 步骤6: 使能帧同步逻辑
    McbspaRegs.SPCR2.bit.FRST = 1;
}

// SPI发送数据函数
Uint16 McBSP_SPI_SendData(Uint16 data)
{
    Uint16 receivedData = 0;

    // 等待发射缓冲区空
    while(!McbspaRegs.SPCR2.bit.XRDY);

    // 写入要发送的数据
    McbspaRegs.DXR1.all = data;

    // 等待接收数据就绪
    while(!McbspaRegs.SPCR1.bit.RRDY);

    // 读取接收到的数据
    receivedData = McbspaRegs.DRR1.all;

    return receivedData;
}

