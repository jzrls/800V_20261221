//***************************************************************************
//  版权所有（C）All rights reserved.
//***************************************************************************

#include <RS422.h>

uint16 SendFrameCnt = 0;
///////CRC
uint16 Cal_CRC(uint16 *ptr, uint16 len)
{
    uint16  crc = 0x00;
    while (len)
    {
        len = len-1;
        crc = crc + *(ptr + len);
    }
    crc = ~crc + 1;
    return (crc & 0x00FF);
}

///////协议发送
void SendHost_Data(void)
{
//    static uint16 SendFrameCnt = 0;
    uint16 CRCData = 0x0;  //CRCData
    uint16 i = 0;

    SendArray[0] = 0x55;    //0xAA  0x55：报文头，两字节
    SendArray[1] = 0xAA;
    SendArray[2] = (SendFrameCnt>>8)&0x00FF;    //包计数高
    SendArray[3] = SendFrameCnt&0x00FF;    //包计数低

    SendArray[4] = 0x01;//保留
    SendArray[5] = 0x01;//保留

    SendArray[6] = 0;
    SendArray[7] = errors1;
    SendArray[8] = errors2;//相电流
    errors1 &= 0xFFFD;     //清周期BIT故障

    SendArray[9] = 0;//转速
    SendArray[10] = Idc_up & 0x00FF;//转速


    SendArray[11] = ia_up & 0x00FF;//保留

    SendArray[12] = ib_up & 0x00FF;
    SendArray[13] = ic_up & 0x00FF;
    if(PLL.PllESpeed_M<0)
    {
        PLL.PllESpeed_M = 0;
    }
    SendArray[14] = ((PLL.PllESpeed_M)>>8) & 0x00FF;        //转速
    SendArray[15] = (PLL.PllESpeed_M) & 0x00FF;
    SendArray[16] = ( (Udc_up/10) >> 1) & 0x00FF;

    SendArray[17] = (temp_control_up & 0xFF00)>>8;             //控制器温度
    SendArray[18] = temp_control_up& 0x00FF;

    SendArray[19] = 0x0;
    SendArray[20] = 0;
    SendArray[21] = (SpeedRef_Temp>>8) & 0x00FF;//转速给定
    SendArray[22] = SpeedRef_Temp & 0x00FF;

    SendArray[23] = (Udc_up & 0xFF00)>>8;   //母线电压
    SendArray[24] = Udc_up& 0x00FF;

    SendArray[25] = 0x41;
    SendArray[26] = 0x00;

    SendArray[27] = 26;
    SendArray[28] = 12;
    SendArray[29] = 1;


    for(i=0;i<30;i++)
    {
         CRCData += SendArray[i];
     }
     CRCData = ~CRCData;
     CRCData += 1;
     SendArray[30] = CRCData & 0x00FF;       //CRCData

    SendFrameCnt++;
}

////
void ReceiveHost(sint16 Data)
{
    static uint16 i = 0;
    static uint16 SciState = 0;
    static uint16 ReceiveArray[15] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
  //  static uint16 Online_En_Cnt = 0;
    static uint16 onlinecn = 0;
    uint16 j = 0;
    uint16 k = 0;
    uint16 CRCData0 = 0;
    uint16 CRCData;

    Data = Data & 0x00FF;

    if(SciState == 0)
    {
        if(Data == 0x55)            // 接收到帧头第一个数据
        {
            SciState = 1;
            ReceiveArray[0] = Data;
        }
        else
        {
            SciState = 0;           // 状态机复位
        }
    }
    else if(SciState == 1)
    {
        if(Data == 0xAA)            // 接收到帧头第二个数据
        {
            SciState = 2;
            ReceiveArray[1] = Data;
            i = 2;
        }
        else
        {
            SciState = 0;           // 状态机复位
        }
    }
    else if(SciState == 2)
    {
        ReceiveArray[i] = Data;
        if(i == 12)    //接收到的数据为 应收长度-1（差一位CRC）
        {
            SciState = 3;
        }
        i++;
    }
    else if(SciState == 3)
    {
        ReceiveArray[13] = Data;     //接收CRC
        for(j=0;j<13;j++)
        {
            CRCData0 += ReceiveArray[j];
        }
        CRCData0 =~CRCData0;
        CRCData0 += 1;
        CRCData = CRCData0&0xFF;

        if(((ReceiveArray[6]== 0x0B)||(ReceiveArray[6]== 0x0C)||(ReceiveArray[6]== 0x0D))&&((ReceiveArray[9]==0x00)||(ReceiveArray[9]==0x03)||(ReceiveArray[9]==0x06)))
        {
            FrameError2 = 0;
            errors1 &= 0xFFFB;
        }
        else
        {
            FrameError2 = 1;
            errors1 |= 0x0004;

        }

        if((Data == CRCData)&&(FrameError2 == 0))         //校验成功
        {
            RS422_FLAG = 1;
            erRcv_B = 0;
            errors1 &= 0xFFF7;
            Model = ReceiveArray[5];
            Motor_Number_B = ReceiveArray[6];
            command = ReceiveArray[9];


            if((ReceiveArray[4] == 0x1A) && (ReceiveArray[5] == 0x2C))
            {
                onlinecn++;
            }
            else
            {
                onlinecn = 0;
            }


            if(onlinecn >= 50)
            {
                Flash_Flag = 0xAA55;
                onlinecn = 0;
            }

            i = 0;
            SciState = 0;
            for(k=0;k<14;k++)
            {
               ReceiveArray[k] = 0;
            }
        }
        else                        //校验失败，清零
        {
            i = 0;
            SciState = 0;
            for(k=0;k<14;k++)
            {
               ReceiveArray[k] = 0;
            }
        }
    }

}
/***********************************************************************
* 函 数 名: StartCommond()
*
* 功能描述: 启动信号指令处理
*
* 输入参数1: 无
*
* 返回值:   无
*
* 函数说明:  无
***********************************************************************/
void StartCommond(void)
{
    StateTest.StartCmd = 1;
}
/***********************************************************************
* 函 数 名: StopCommond()
*
* 功能描述: 停止信号指令处理
*
* 输入参数1: 无
*
* 返回值:   无
*
* 函数说明:  无
***********************************************************************/
void StopCommond(void)
{
    StateTest.StartCmd = 0;
    AsrPI.Speed_Ref = 0;
    SpeedRef_Temp = 0;
}
/***********************************************************************
* 函 数 名: SpeedCommond()
*
* 功能描述: 速度给定信号指令处理
*
* 输入参数1: sint16 DataH    收到数据高八位
*
* 输入参数2: sint16 DataL    收到数据低八位
*
* 返回值:   无
*
* 函数说明:  无
***********************************************************************/
void SpeedCommond(sint16 DataH)
{
//    AsrPI.Speed_Ref = DataH;    //输入速度给定值
    SpeedRef_Temp  = DataH;

}

void RS422Work(void)
{
    SendHost_Data();
 //   TranSCIA_Array_FIFO(SendArray, 31);     //FIFO发送
 //   TranSCIB_Array_FIFO(SendArray, 31);     //FIFO发送
    TranSCIB_Array_FIFO(SendArray, 31);     //FIFO发送
    ia_up = 0;                              //A相电流
    ib_up = 0;                              //B相电流
    ic_up = 0;                              //C相电流
}


//end of file

