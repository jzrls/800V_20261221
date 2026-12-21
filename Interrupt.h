/*----------------------------------------------------------------------------
 * 文件名：Interrupt.h
 * 当前版本: V1.0
 * 创建日期: 2025年10月19日15:00 V1.00
 * 创建人:
 * 修 改 人:
 * 日    期:
 * 修改内容：
 ---------------------------------------------------------------------------*/

#ifndef INTERRUPT_H_
#define INTERRUPT_H_

#include "DSP2833x_Device.h"     // DSP2833x 头文件
#include "Platform_Types.h"
#include "GlobalVarible.h"

void Assign_ISR(void);
void ClcMainISR_ACK(void);


#endif /* ASW_RS422_V7_H_ */

