// TI File $Revision: /main/1 $
// Checkin $Date: August 18, 2006   13:46:25 $
//###########################################################################
//
// FILE:	DSP2833x_Gpio.c
//
// TITLE:	DSP2833x General Purpose I/O Initialization & Support Functions.
//
//###########################################################################
// $TI Release: DSP2833x Header Files V1.01 $
// $Release Date: September 26, 2007 $
//###########################################################################

#include "DSP2833x_Device.h"     // DSP2833x Headerfile Include File
#include "DSP2833x_Examples.h"   // DSP2833x Examples Include File

//---------------------------------------------------------------------------
// InitGpio: 
//---------------------------------------------------------------------------
// This function initializes the Gpio to a known (default) state.
//
// For more details on configuring GPIO's as peripheral functions,
// refer to the individual peripheral examples and/or GPIO setup example. 
void InitGpio(void)
{
   EALLOW;
   
   // Each GPIO pin can be: 
   // a) a GPIO input/output
   // b) peripheral function 1
   // c) peripheral function 2
   // d) peripheral function 3
   // By default, all are GPIO Inputs 
  // GpioCtrlRegs.GPAPUD.all = 0xffff;      // Pullup's disabled GPIO0-GPIO31
   GpioCtrlRegs.GPAMUX1.bit.GPIO0 = 1;///EPWM1A
   GpioCtrlRegs.GPAMUX1.bit.GPIO1 = 1;///EPWM1B
   GpioCtrlRegs.GPAMUX1.bit.GPIO2 = 1;///EPWM2A
   GpioCtrlRegs.GPAMUX1.bit.GPIO3 = 1;///EPWM2B
   GpioCtrlRegs.GPAMUX1.bit.GPIO4 = 1;///EPWM3A
   GpioCtrlRegs.GPAMUX1.bit.GPIO5 = 1;///EPWM3B
   //
   GpioCtrlRegs.GPAMUX2.bit.GPIO20 = 2;///
   GpioCtrlRegs.GPAMUX2.bit.GPIO21 = 2;///
//   GpioCtrlRegs.GPAMUX2.bit.GPIO22 = 2;///

   GpioCtrlRegs.GPAMUX1.bit.GPIO6 = 0;///EPWM3B
   GpioCtrlRegs.GPADIR.bit.GPIO6 = 1;///EPWM3B

   GpioCtrlRegs.GPBMUX1.bit.GPIO39 = 0;///EPWM3B
   GpioCtrlRegs.GPBDIR.bit.GPIO39 = 1;///EPWM3B

   GpioCtrlRegs.GPAMUX1.bit.GPIO7 = 0;//
   GpioCtrlRegs.GPADIR.bit.GPIO7 = 1;//

//   GpioCtrlRegs.GPBMUX2.bit.GPIO62 = 1;     // SCIRXDC
//   GpioCtrlRegs.GPBMUX2.bit.GPIO63 = 1;     // SCITXDC

//   GpioCtrlRegs.GPAMUX1.bit.GPIO14 = 2;     // SCIRXDB
//   GpioCtrlRegs.GPAMUX1.bit.GPIO15 = 2;     // SCITXDB
   GpioCtrlRegs.GPAMUX2.bit.GPIO22 = 3;///
   GpioCtrlRegs.GPAMUX2.bit.GPIO23 = 3;///

   ///旋变信号
   GpioCtrlRegs.GPAMUX2.bit.GPIO17 = 0;///
   GpioCtrlRegs.GPADIR.bit.GPIO17 = 1;///

   GpioCtrlRegs.GPAMUX2.bit.GPIO16 = 0;///
   GpioCtrlRegs.GPADIR.bit.GPIO16 = 0;///

   //--------------------------------------------------------------------------------------
   //  GPIO-12 - PIN FUNCTION = TZ1_OC_Idc_PreC
   //GpioCtrlRegs.GPAMUX1.bit.GPIO12 = 0; // 0=GPIO,  1=TZ1,  2=CANTX-B,  3=MDX-B
     GpioCtrlRegs.GPAMUX1.bit.GPIO12 = 1;
     GpioCtrlRegs.GPADIR.bit.GPIO12 = 0;     // 1=OUTput,  0=INput
     GpioCtrlRegs.GPAPUD.bit.GPIO12 = 0; // 0: 使能上拉
   //  GpioDataRegs.GPACLEAR.bit.GPIO12 = 1;   // uncomment if --> Set Low initially
   //  GpioDataRegs.GPASET.bit.GPIO12 = 1;     // uncomment if --> Set High initially
   //  GpioCtrlRegs.GPAQSEL1.bit.GPIO12 = 0x11;    //00=Synchronize to SYSCLKOUT only. Valid for both peripheral and GPIO pins.
                                               //01=Qualification using 3 samples. Valid for GPIO or a peripheral function.
                                               //10=Qualification using 6 samples. Valid for GPIO or a peripheral function.
                                               //11=Asynchronous. (no qualification). This option applies to peripherals only.
   //--------------------------------------------------------------------------------------
   //  GPIO-13 - PIN FUNCTION = TZ2_OC_Iac
   GpioCtrlRegs.GPAMUX1.bit.GPIO13 = 1; // 0=GPIO,  1=TZ2,  2=CANRX-B,  3=MDR-B
   GpioCtrlRegs.GPADIR.bit.GPIO13 = 0;     // 1=OUTput,  0=INput
   GpioCtrlRegs.GPAPUD.bit.GPIO13 = 0; // 0: 使能上拉
   //  GpioDataRegs.GPACLEAR.bit.GPIO13 = 1;   // uncomment if --> Set Low initially
   //  GpioDataRegs.GPASET.bit.GPIO13 = 1;     // uncomment if --> Set High initially
   //  GpioCtrlRegs.GPAQSEL1.bit.GPIO13 = 0x11;    //00=Synchronize to SYSCLKOUT only. Valid for both peripheral and GPIO pins.
                                               //01=Qualification using 3 samples. Valid for GPIO or a peripheral function.
                                               //10=Qualification using 6 samples. Valid for GPIO or a peripheral function.
                                               //11=Asynchronous. (no qualification). This option applies to peripherals only.
   //--------------------------------------------------------------------------------------

//   GpioCtrlRegs.GPAMUX2.bit.GPIO18 = 0;///
//   GpioCtrlRegs.GPADIR.bit.GPIO18 = 1;///
//
//   GpioCtrlRegs.GPAMUX2.bit.GPIO19 = 0;///
//   GpioCtrlRegs.GPADIR.bit.GPIO19 = 1;///

//   GpioCtrlRegs.GPAMUX2.bit.GPIO23 = 0;///
//   GpioCtrlRegs.GPADIR.bit.GPIO23 = 1;///

     GpioCtrlRegs.GPBMUX2.bit.GPIO49 = 0;//硬线启停控制引脚
     GpioCtrlRegs.GPBDIR.bit.GPIO49 = 0;//硬线启停控制引脚

     GpioCtrlRegs.GPAMUX2.bit.GPIO26 = 0;//状态反馈引脚
     GpioCtrlRegs.GPADIR.bit.GPIO26 = 1;//状态反馈引脚
   //  GpioDataRegs.GPBDAT.bit.GPIO49 = 1;

   // Each input can have different qualification
   // a) input synchronized to SYSCLKOUT
   // b) input qualified by a sampling window
   // c) input sent asynchronously (valid for peripheral inputs only)
//   GpioCtrlRegs.GPAQSEL1.all = 0x0000;    // GPIO0-GPIO15 Synch to SYSCLKOUT
//   GpioCtrlRegs.GPAQSEL2.all = 0x0000;    // GPIO16-GPIO31 Synch to SYSCLKOUT
//   GpioCtrlRegs.GPBQSEL1.all = 0x0000;    // GPIO32-GPIO39 Synch to SYSCLKOUT
//   GpioCtrlRegs.GPBQSEL2.all = 0x0000;    // GPIO48-GPIO63 Synch to SYSCLKOUT

   // Pull-ups can be enabled or disabled. 
//   GpioCtrlRegs.GPAPUD.all = 0x0000;      // Pullup's enabled GPIO0-GPIO31
//   GpioCtrlRegs.GPBPUD.all = 0xffff;//0x0000;      // Pullup's enabled GPIO32-GPIO63
//   GpioCtrlRegs.GPCPUD.all = 0x0000;      // Pullup's enabled GPIO64-GPIO79

   //GpioCtrlRegs.GPAPUD.all = 0xFFFF;    // Pullup's disabled GPIO0-GPIO31
   //GpioCtrlRegs.GPBPUD.all = 0xFFFF;    // Pullup's disabled GPIO32-GPIO34
   //GpioCtrlRegs.GPCPUD.all = 0xFFFF     // Pullup's disabled GPIO64-GPIO79

   EDIS;

}	
	
//===========================================================================
// End of file.
//===========================================================================
