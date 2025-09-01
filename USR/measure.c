#include "pbdata.h"
StructPowerParameter Voltage, Current, THDi, THDu, Q, S, P,SecondSideCurrent,DriveVoltage;
StructTempeture Temperature, PowerVol;
UnionCalbration Calbration[2];
UnionCalculate Calculate;
StructPowerFcator PowerFcator;
UnionFaultStyle FaultStyle;
StructRatio  GetRatio; 
StructADC ADC = {
    .DCBase = {2048},
};
// 3950K 10k热敏电阻所对应的R-T对照表  -20℃~119℃
const uint32_t  NTC[160] = {
	104600,102500,96800,91420,86380,81650,77200,73030,69110,65420,
	61950,58690,55620,52730,50010,47450,45030,42750,40600,38570,
    36660,34850,33140,31530,30000,28560,27190,25900,24680,23520,
    22420,21380,20400,19470,18580,17740,16940,16190,15470,14780,
    14130,13520,12930,12370,11840,11340,10860,10400,9967,9552,9157,
    8780,8421,8078,7752,7440,7143,6859,6588,6329,6082,5845,5620,5404,
    5197,5000,4811,4630,4457,4292,4133,3982,3836,3697,3563,3435,3312,
    3195,3082,2973,2869,2770,2674,2582,2494,2409,2327,2249,2173,2101,
    2031,1964,1900,1838,1778,1721,1666,1613,1561,1512,1464,1419,1374,
    1332,1291,1251,1213,1176,1141,1107,1073,1042,1011,981,952,924,898,
    872,847,822,799,776,754,733,712,692,673,655,637,619,602,586,570,
    555,540,525,511,498,485,472,460,448,436,425,414,403,393,383,373,
    363,354,345,336,328,320,312,304,296,289,282,
};
const uint32_t REF_RES_VAL = 3300; // 分压电阻3.3K

const uint16_t Compensationfactor[32]={0,4,8,12,15,19,23,27,30,34,38,41,45,49,52,56,59,63,66,69,73,76,79,83,86,89,93,96,99,102,105,108};
uint8_t i_lost_flag = 0;
void AD_Sum(uint16_t *ADCxConvertedData, long int *ResultSum, uint8_t ChangeCount) // 计算实时平方和
{
    uint8_t i = 0, j = 0;
    long int AdcValueHC = 0;
    long int AdcValueADD = 0;
    for (i = 0; i < ChangeCount; i++)
    {
        for (j = 0; j < ADCPOINT; j++)
        {
            AdcValueHC = ADC.aADCxSavedData[i][j];
            AdcValueADD = *ResultSum;
            *ResultSum = AdcValueADD + AdcValueHC; // 累加
        }
        ResultSum++;
    }
}

/*----------------------------------------------------------
 计算基准函数
    ---------------------------------------------------------------*/
void Calculated_reference_value(long int *SquaresData, uint32_t *ResultData, uint8_t ChangeCount)
{
    uint8_t j = 0;
    long int AdcValueHC = 0;
    for (j = 0; j < ChangeCount; j++)
    {
        AdcValueHC = *SquaresData;
        *ResultData = AdcValueHC / ADCPOINT;
        SquaresData++;
        ResultData++;
    }
}

void Reference_Parameter_Comparison(void)
{
    u8 i = 0;
    static uint32_t DC_OffsetRef[3][2][2] = {0};
    for (i = 0; i < 2; i++)
    {
        DC_OffsetRef[ADC.Sequence][i][1] = DC_OffsetRef[ADC.Sequence][i][0]; // AL
        DC_OffsetRef[ADC.Sequence][i][0] = ADC.DCBase[i];
        ADC.DCBase[i] = abs((int)ADC.DCBase[i] - 2048) > 300 ? DC_OffsetRef[ADC.Sequence][i][1] : DC_OffsetRef[ADC.Sequence][i][0];
    }
}

void AD_Effective_value(uint8_t ChangeCount) //
{
    uint8_t j = 0;
    long int AdcValueHC = 0;
//    for (i = 0; i < ChangeCount; i++)
//    {
        for (j = 0; j < ADCPOINT; j++)
        {
            AdcValueHC = ADC.aADCxSavedData[0][j] - ADC.DCBase[0];
            ADC.SSignal[0][j] = AdcValueHC * (1000 + Calbration[0].factor.percent[0]) / 1000;  //校准百分比精确到0.1%
        }
//    }
}

void AD_Effective_value1(uint8_t ChangeCount) //
{
    uint8_t j = 0;
    long int AdcValueHC = 0;
//    for (i = 0; i < ChangeCount; i++)
//    {
        for (j = 0; j < ADCPOINT; j++)
        {
            AdcValueHC = ADC.aADCxSavedData[1][j] - ADC.DCBase[1];
            ADC.SSignal[1][j] = AdcValueHC * (1000 + Calbration[0].factor.percent[1]) / 1000;  //校准百分比精确到0.1%
        }
//    }
}


void Sum_Square(long int *ADCxConvertedData, long int *ResultSum, uint8_t ChangeCount) // 计算实时平方和
{
    uint8_t i = 0, j = 0;
    long int AdcValueHC = 0;
    long int AdcValueADD = 0;
    for (i = 0; i < ChangeCount; i++)
    {
        for (j = 0; j < ADCPOINT; j++)
        {
            AdcValueHC = ADC.SSignal[i][j] * ADC.SSignal[i][j]; // 平方
            AdcValueADD = *ResultSum;
            *ResultSum = AdcValueADD + AdcValueHC; // 累加
        }
        ResultSum++;
    }
}

/*----------------------------------------------------------
有效值计算函数
---------------------------------------------------------------*/
void Valid_Values_calculation(long int *SquaresData, uint32_t *ResultData, uint8_t ChangeCount)
{
    uint8_t j = 0;
    long int AdcValueHC = 0;
    for (j = 0; j < ChangeCount; j++)
    {
        AdcValueHC = *SquaresData;
        *ResultData = sqrt(AdcValueHC); // 64个数平方和开方取平均数>>6
        SquaresData++;
        ResultData++;
    }
}
/*----------------------------------------------------------------
    电参数计算函数
    ---------------------------------------------------------------*/
void Power_factor_calculation(void)
{   
//	uint8_t i;
//    static uint8_t count = 0;
    Voltage.Realtime = ((ADC.Valid_Values[0] * Calculate.factor.Voltage + 2048) >> 12) + Calbration[0].factor.parameters[0];
    SecondSideCurrent.Realtime=((ADC.Valid_Values[1] * Calculate.factor.Current + 2048) >> 12) ;
	if(SecondSideCurrent.Realtime<=3) SecondSideCurrent.Realtime=0;
	
    Current.Realtime = SecondSideCurrent.Realtime * SYS_EepromParameter[0].basic.CT + Calbration[0].factor.parameters[1];
    Current.buff[0]=Current.Realtime;
//	for(i=31;i>0;i--)
//	{
//	   Current.buff[i] = Current.buff[i-1];
//	}
//	bubbleSort32(&Current.buff[0], 32);
//	for(i=8;i<24;i++)
//	{
//	   Current.sum = Current.sum + Current.buff[i];
//	}
//	Current.AVR = ((Current.sum + 8) >> 4)/(1-(float)Compensationfactor[Networking_Inf.oline_slave_number]/1000.0);
//	Current.sum = 0;
//	
//	Voltage.sum = Voltage.sum + Voltage.Realtime;
////    Current.sum = Current.sum + Current.Realtime;
//    SecondSideCurrent.sum = SecondSideCurrent.sum+SecondSideCurrent.Realtime;
//    if (++count >= 64)
//    {
//        count = 0;
//        Voltage.AVR = (Voltage.sum + 32) >> 6;
//        Voltage.sum = 0;
////        Current.AVR = ((Current.sum + 32) >> 6)*(1+(float)Compensationfactor[Networking_Inf.oline_slave_number]/1000.0);
////        Current.sum = 0;
//        SecondSideCurrent.AVR=(SecondSideCurrent.sum+32)>>6;
//        SecondSideCurrent.sum=0;
//    }
//	if (Current.AVR < 10)
//	{
//		Current.AVR= 0;
//		i_lost_flag = 1;
//	}
//	else
//	{
//		i_lost_flag = 0;
//	}
//	
//		if(Current.AVR>99999)
//		{
//		 Current.AVR=99999;
//		}
//		S.AVR=Voltage.AVR*Current.AVR;
}
void Power_factor_AvrCalculation(void)
{
	 uint8_t i;
    static uint8_t count = 0;
  for(i=31;i>0;i--)
	{
	   Current.buff[i] = Current.buff[i-1];
	}
	bubbleSort32(&Current.buff[0], 32);
	for(i=8;i<24;i++)
	{
	   Current.sum = Current.sum + Current.buff[i];
	}
//	Current.AVR = ((Current.sum + 8) >> 4)/(1-(float)Compensationfactor[Networking_Inf.oline_slave_number]/1000.0);
	Current.sum = 0;
	
	Voltage.sum = Voltage.sum + Voltage.Realtime;
//    Current.sum = Current.sum + Current.Realtime;
    SecondSideCurrent.sum = SecondSideCurrent.sum+SecondSideCurrent.Realtime;
    if (++count >= 64)
    {
        count = 0;
        Voltage.AVR = (Voltage.sum + 32) >> 6;
        Voltage.sum = 0;
//        Current.AVR = ((Current.sum + 32) >> 6)*(1+(float)Compensationfactor[Networking_Inf.oline_slave_number]/1000.0);
//        Current.sum = 0;
        SecondSideCurrent.AVR=(SecondSideCurrent.sum+32)>>6;
        SecondSideCurrent.sum=0;
    }
	if (Current.AVR < 10)
	{
		Current.AVR= 0;
		i_lost_flag = 1;
	}
	else
	{
		i_lost_flag = 0;
	}
	
		if(Current.AVR>99999)
		{
		 Current.AVR=99999;
		}
		S.AVR=Voltage.AVR*Current.AVR;
}


void Powerfactor_calculation(void)
{ 
	uint8_t i=0;
    PowerFcator.RealTimePhaseAngle = (Time.PhaseDdfference * 360 /(float)FrenTime ); // 20000.0   相位差（度） 	=时间差（电压电流）/周期 *360
    if (PowerFcator.RealTimePhaseAngle > 90)
        PowerFcator.RealTimePhaseAngle = PowerFcator.RealTimePhaseAngle - 90;
    else
        PowerFcator.RealTimePhaseAngle = 90 - PowerFcator.RealTimePhaseAngle;
    PowerFcator.RealTimePhaseAngle = PowerFcator.RealTimePhaseAngle * 2 * 314 / 36000; // 相位差（度） 	=时间差（电压电流）/周期 *360
	
//  PowerFcator.RealTimedata=cos(PowerFcator.PhaseAngle) * 1000 ;
//	PowerFcator.Buff[0]= PowerFcator.RealTimedata;
//	PowerFcator.RealTimePhaseAngle=PowerFcator.RealTimePhaseAngle * 2 * 3.14 / 360.0; // 相位差（度） 	=时间差（电压电流）/周期 *360
	
//	PowerFcator.RealTimePhaseAngle = Time.PhaseDdfference * 6.2832 / (float)FrenTime;
	PowerFcator.PhaseAngleBuff[0]=PowerFcator.RealTimePhaseAngle; 
		
	PowerFcator.IfBuff[0]= PowerFcator.realtimeIflag;
	for(i=9;i>0;i--)
	{
	  PowerFcator.PhaseAngleBuff[i]=PowerFcator.PhaseAngleBuff[i-1];	
//	  PowerFcator.Buff[i]=PowerFcator.Buff[i-1];
	  PowerFcator.IfBuff[i]=PowerFcator.IfBuff[i-1];	
	}
	for(i=1;i<10;i++)
	{
		  if(PowerFcator.IfBuff[0]!=PowerFcator.IfBuff[i])
		  {
			  break;
		  }
	}
	if(i==10)
	{
//		bubbleSort32(&PowerFcator.Buff[0], 10); 
		bubbleSort32(&PowerFcator.PhaseAngleBuff[0], 10);
		for(i=2;i<8;i++)
		{
//		  PowerFcator.Sumdata = PowerFcator.Sumdata+PowerFcator.Buff[i];
		  PowerFcator.SumPhaseAngle = PowerFcator.SumPhaseAngle+PowerFcator.PhaseAngleBuff[i];	
		}
//		PowerFcator.data = PowerFcator.Sumdata /6;
//		PowerFcator.Sumdata = 0;
		
		PowerFcator.PhaseAngle = PowerFcator.SumPhaseAngle/6;
		PowerFcator.SumPhaseAngle = 0;
		
		PowerFcator.Iflag = PowerFcator.IfBuff[0]; 
		PowerFcator.data = cos(PowerFcator.PhaseAngle) * 1000 ;
    }	
}

void QP_calculation(void)
{
	uint8_t i;
	static uint8_t  count=0;
	 
//	  P.sum =P.sum + (S.AVR * PowerFcator.data * 1.732 / 100000) ;
	  P.sum =P.sum + (S.AVR * ((float)PowerFcator.data/100000.0) /  1.732 ) ;
//	  Q.sum =Q.sum + sin(PowerFcator.PhaseAngle) * S.AVR * 30/1732;
      Q.Realtime =  (S.AVR * 30/1732)*sin(PowerFcator.PhaseAngle) ;
      Q.buff[0]=Q.Realtime;
    for(i=31;i>0;i--)
	{
	  Q.buff[i]=Q.buff[i-1];
	}
	bubbleSort32(&Q.buff[0], 32);
	for(i=8;i<24;i++)
	{
	   Q.sum=Q.sum+ Q.buff[i];
	}
    Q.AVR = Q.sum>>4;
	Q.sum=0;
    if(++count==32)
	{
		count=0;
		P.AVR=P.sum>>5; P.sum=0;
//		    Q.AVR=Q.sum>>5;Q.sum=0;
//			if(Q.AVR<100)Q.AVR=0;
	}
	
    if (Current.AVR < 5 * SYS_EepromParameter[0].basic.CT)
		{
               i_lost_flag = 1;
			   P.AVR=0;
			   Q.AVR=0;
				Current.AVR = 0;
		}
    else
        i_lost_flag = 0;		
}



void  AutoGetCT(void)
{	
//	  static uint16_t GetRatioTime=0;
//	  if((SYS_RunState.bit.Master_Slave == Master) && Networking_Inf.network_state && SYS_EepromParameter[0].basic.CT==1)
//	  {   
//		 switch(GetRatio.Runing) 
//		 {
//			 case 0:
//				  GetRatio.Runing=1;  //进入自动获取CT变比程序
//			     
//             break;
//             case 1:
//				  if(++GetRatioTime==500) //延时10S
//				  {
//					GetRatioTime=0;  
//				    GetRatio.Runing=2;
//				  }
//             break;				 
//             case 2://获取当前电压电流功率因数角
//					GetRatio.Current[0]= Current.AVR; 
//					GetRatio.Voltage[0]= Voltage.AVR;
//					GetRatio.PhaseAngle[0]=PowerFcator.PhaseAngle; 
//			        GetRatio.Runing=3;	
//			 break;
//             case 3://根据状态吸合/释放电容器			 
//				   if(ActStateFlag.bit.GC1)  
//				   {				   
//					 SwitchControl.Command[0] = 2;
//					 SwitchControl.Command[1] = 2;
//				   }
//				   else
//				   {
//					 SwitchControl.Command[0] = 1;
//					 SwitchControl.Command[1] = 1;
//				   }	  
//					GetRatio.Runing=4;		
//             break;	
//             case 4://延时10S
//				 if(++GetRatioTime==500)
//				  {
//					GetRatioTime=0;  
//				    GetRatio.Runing=5;
//				  }			 
//             break;					 
//		     case 5://获取当前电压电流功率因数角
//				  GetRatio.Current[1]= Current.AVR; 
//				  GetRatio.Voltage[1]= Voltage.AVR;
//				  GetRatio.PhaseAngle[1]=PowerFcator.PhaseAngle;  

//				if(ActStateFlag.bit.GC1)
//			    {				   
//				 SwitchControl.Command[0] = 2;
//				 SwitchControl.Command[1] = 2;
//			    }
//				GetRatio.Runing=6;	
//             break;	
//			 case 6://计算无功功率变化，获取CT变比				
//			    GetRatio.Q = GetRatio.Current[0] * GetRatio.Voltage[0] * sin(GetRatio.PhaseAngle[0])-GetRatio.Current[1]*GetRatio.Voltage[1]*sin(GetRatio.PhaseAngle[1]);			   
//				GetRatio.Qr=  SYS_EepromParameter[0].basic.Capacity1*((GetRatio.Voltage[1]*GetRatio.Voltage[1])/(SYS_Un * SYS_Un)) ;
//			    GetRatio.CT = GetRatio.Qr*100*100/GetRatio.Q;
//				SYS_EepromParameter[0].basic.CT= GetRatio.CT;
//			    SaveFlag.bit.SetParameter = 1;
//			    GetRatio.Runing=0;	
//             break;
//             default:break;			 
//		 }
//	 }		 
}


// 温度计算函数
void Temperature_calculation(void)
{
    uint8_t i;
    static uint8_t Temperaturecount = 0;
    for(i=0;i<ADCPOINT;i++)
    {
        Temperature.ADCsum=Temperature.ADCsum+ADC.aADCxSavedData[2][i];
    }
    Temperature.V = (Temperature.ADCsum / 64 * 330 + 2048) >> 12;
    Temperature.ADCsum = 0;
    
    Temperature.Realtime = CalcuTemp(Temperature.V) ;//* (100 + Calbration[0].factor.percent[5]) / 100 + Calbration[0].factor.parameters[5];
    Temperature.sum = Temperature.sum + Temperature.Realtime;
    if(++Temperaturecount >= 64)
    {
	    Temperaturecount=0;
      Temperature.AVR = Temperature.sum/640;
      Temperature.sum = 0;  
    }   
   if(Temperature.AVR<=-40)
	{
	   Temperature.AVR=119;
	}	
}
/*************************************************************************************************
 * 函数名: CalcuTemp
 * 参  数: 无
 * 返回值: 无
 * 描  述: 根据计算的阻值来查表，获取对应温度
 *************************************************************************************************/
int16_t CalcuTemp(uint16_t getdata)
{
	uint8_t i;
	uint8_t TempeMiddle = 79;
	int16_t Temperature;
	uint32_t resis;
	// resis = (uint32_t)(300-getdata)*REF_RES_VAL/getdata; //计算热敏电阻的阻值
	resis = (uint32_t)getdata * REF_RES_VAL / (330 - getdata);
	if (resis >= NTC[0])
	{
		Temperature = -400;
	}
	else if (resis <= NTC[139])
	{
		Temperature = 1190;
	}
	else
	{
		i = TempeMiddle;
		if (resis > NTC[i])
		{
			for (i = TempeMiddle - 1; i > 0; i--)
			{
				if (resis <= NTC[i]) // NTC[i+1] < resis < NTC[i]
				{
					break;
				}
			}
		}
		else
		{
			for (i = TempeMiddle + 1; i < 160; i++)
			{
				if (resis > NTC[i]) // NTC[i-1] < resis < NTC[i]
				{
					break;
				}
			}
			i--;
		}
		TempeMiddle = i;
		Temperature = (uint16_t)(TempeMiddle - 41) * 10 + (NTC[i] - resis) * 10 / (NTC[i] - NTC[i + 1]);
	}
	return Temperature;
}



//uint16_t RatioData[20]={100,200,}

/*************************************************************************************************
 * 函数名: CalcuTemp
 * 参  数: 无
 * 返回值: 无
 * 描  述: 根据计算的阻值来查表，获取对应温度
 *************************************************************************************************/
int16_t CalcuRatio(uint16_t getdata)
{
    uint8_t i;
    uint8_t RatioMiddle = 70;
    int16_t Ratio;
    if (getdata >= NTC[0])
    {
        Ratio = -200;
    }
    else if (getdata <= NTC[139])
    {
        Ratio = 1190;
    }
    else
    {
        i = RatioMiddle;
        if (getdata > NTC[i])
        {
            for (i = RatioMiddle - 1; i > 0; i--)
            {
                if (getdata <= NTC[i]) // NTC[i+1] < resis < NTC[i]
                {
                    break;
                }
            }
        }
        else
        {
            for (i = RatioMiddle + 1; i < 120; i++)
            {
                if (getdata > NTC[i]) // NTC[i-1] < resis < NTC[i]
                {
                    break;
                }
            }
            i--;
        }
        RatioMiddle = i;

        Ratio = (uint16_t)(RatioMiddle - 20) * 10 + (NTC[i] - getdata) * 10 / (NTC[i] - NTC[i + 1]);
    }
    return Ratio;
}

/*************************************************************************************************
 * 函数名: DriveVoltage_calculation
 * 参  数: 无
 * 返回值: 无
 * 描  述: 根据计算继电器驱动电压
 *************************************************************************************************/
void DriveVoltage_calculation(void)
{
    uint8_t i;
//    static uint8_t count = 0;
    for(i=0;i<ADCPOINT;i++)
    {
        DriveVoltage.sum=DriveVoltage.sum+ADC.aADCxSavedData[3][i];
    }
    DriveVoltage.Realtime = ((DriveVoltage.sum / 64 * 330 + 2048) >> 12)*212/12;
    DriveVoltage.sum = 0;    	 
}

