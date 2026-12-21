//***************************************************************************
//  版权所有（C）All rights reserved.
//***************************************************************************

#include <Interrupt.h>
#include "SCI.h"
extern interrupt void MainISR(void);

void Assign_ISR(void)
{
// Disable CPU interrupts
    DINT;

    EALLOW;
    PieVectTable.ADCINT = &MainISR;
    PieVectTable.SCITXINTB = &SCIBTX_ISR;
    PieVectTable.SCIRXINTB = &SCIBRX_ISR;
    EDIS;

// Disable CPU interrupts and clear all CPU interrupt flags:
    IER = 0x0000;
    IFR = 0x0000;

   // IER |= M_INT3;
    IER |= M_INT1;
    IER |= M_INT9;

/******Enable PIE Interrupts*****************/
  //  PieCtrlRegs.PIEIER3.bit.INTx1 = 1;    // 中断PIE使能
    PieCtrlRegs.PIEIER1.bit.INTx6 = 1;    // 中断PIE使能
    PieCtrlRegs.PIEIER9.bit.INTx3 = 1;    // 中断PIE使能 SCIBRX
    PieCtrlRegs.PIEIER9.bit.INTx4 = 1;    // 中断PIE使能 SCIBTX


// Enable global Interrupts and higher priority real-time debug events:
    EINT;   // Enable Global interrupt INTM
    ERTM;   // Enable Global realtime interrupt DBGM

}


////
void ClcMainISR_ACK(void)
{
    PieCtrlRegs.PIEACK.all |= PIEACK_GROUP1;
    AdcRegs.ADCST.bit.INT_SEQ1_CLR = 1;            //清除中断标志位
    AdcRegs.ADCTRL2.bit.RST_SEQ1 = 1;
    EINT;
}
////
//end of file

