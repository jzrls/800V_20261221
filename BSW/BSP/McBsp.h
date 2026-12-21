//***************************************************************************
//  版权所有（C）All rights reserved.
//***************************************************************************
//  文件名: McBsp.h

// 文件版本: 1.0

//***************************************************************************
//----------------------------------版本记录---------------------------------
//***************************************************************************
#include "DSP2833x_Device.h"     // DSP2833x 头文件
#include "Platform_Types.h"
//#include "IQmath.h"
#include "DSP2833x_Mcbsp.h"
//#include "DSP2833x_EPwm_defines.h"



#ifndef BSW_DRIVER_BSW_MCBSP_H_
#define BSW_DRIVER_BSW_MCBSP_H_


////
void McBSP_SPI_Master_Init(void);
///
Uint16 McBSP_SPI_SendData(Uint16 data);


#endif /* BSW_DRIVER_BSW_PWM_H_ */
