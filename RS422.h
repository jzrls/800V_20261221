/*----------------------------------------------------------------------------
 * 文件名：SCI_RS422.h
 * 当前版本: V1.0
 * 创建日期: 2025年10月19日15:00 V1.00
 * 创建人:
 * 修 改 人:
 * 日    期:
 * 修改内容：
 ---------------------------------------------------------------------------*/

#ifndef ASW_RS422_V7_H_
#define ASW_RS422_V7_H_

#include "DSP2833x_Device.h"     // DSP2833x 头文件
#include "Platform_Types.h"
#include "GlobalVarible.h"
#include "SCI.h"

uint16 Cal_CRC(uint16 *ptr, uint16 len);
void SendHost_Data(void);
void ReceiveHost(sint16 Data);
void StartCommond(void);
void StopCommond(void);
void SpeedCommond(sint16 DataH);
void RS422Work(void);


#endif /* ASW_RS422_V7_H_ */

