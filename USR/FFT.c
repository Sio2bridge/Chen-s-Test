#include "pbdata.h"
#include <math.h>
STRUCT_FFT_TYPEDEF FFT; /* 定义内置结构体 保存波形信息 */

// float pi = 3.1415926;
// long BufINArray[FFT_POINTS], BufOutArray[FFT_POINTS / 2];
// long lBufMagArray[FFT_POINTS / 2]; // FFT变换相关变量

// long Amp_buff[FFT_POINTS / 2]; // U、I幅值相位，信号相位差
// float phase_buff[FFT_POINTS / 2];

const double FFTFactor[16] = {1.000000, 1.000000, 1.003217763, 1.09985826, 1.019138658, 1.130842984, 1.04548188, 1.06266331, 1.083014188, 1.5741106083, 1.133673458, 1.564069656, 1.19865468, 1.637500646, 1.000000, 1.000000};
 float  sin_tab[NUM_FFT]={0,0.097967609, 0.194992693, 0.290141792,0.382499497,0.471177254,0.555321913,0.634123934,0.706825181,0.77272621,
    0.831193,0.881663054, 0.923650812,0.956752317,0.980649106,0.995111274,0.999999683,0.995267302,0.980959662,0.957214412, 0.924260001,
    0.882413476,0.832077435,0.773736149, 0.707950909, 0.635354619,0.556645715,0.472581438,0.383970553, 0.291665567, 0.196554527,
    0.099552477,0.001592653,-0.096382494,-0.193430364,-0.288617281, -0.381027471,-0.469771875,-0.553996702,-0.632891641,-0.705697661,
    -0.77171431,-0.830306456,-0.880910396,-0.92303928,-0.956287795,-0.980336063,-0.994952721,-0.999997146,-0.995420806,-0.981267729,
    -0.957674079,-0.924866846,-0.88316166,-0.83295976,-0.774744126,-0.70907484,-0.636583693,-0.557968105,-0.473984423,-0.385440635,
    -0.293188602,-0.198115863,0.101137092,};
 float cos_tab[NUM_FFT]={1,0.995189604,0.980804695,0.956983668,0.923955699,0.882038545,0.831635481,0.773231425,0.707388269,0.634739478,
    0.55598399,0.471879496,0.383235147,0.290903772,0.195773672,0.098760074,0.000796327,-0.097175082,-0.19421159,-0.289379628,-0.381763605,-0.470474714,
    -0.554659483,-0.633507988,-0.706261645,-0.772220505,-0.830749991,-0.881287005,-0.923345339,-0.956520359,-0.980492895,-0.995032313,
    -0.999998732,-0.99534437,-0.981114007,-0.957444549,-0.924563717,-0.882787848,-0.832518861,-0.774240383,-0.708513099,-0.635969358,
    -0.557307087,-0.47328308,-0.384705716,-0.292427177,-0.197335257,-0.100344816,-0.002388978,0.095589844,0.192649015,0.287854751,
    0.380291096,0.469068739,0.553333569,0.632274892,0.705133229,0.771207626,0.829862394,0.880533229,0.922732636,0.956054624,
    0.980178609,0.994872499};

float ArrayR[NUM_FFT];
float ArrayI[NUM_FFT];
/**
 * @brief  wave结构体初始化
 * @param  [in]
 *   @arg  None
 * @retval None
 */
//static void fft_struct_init(void)
//{
//    FFT.flag = 0;
//    //    FFT.index = FFT_POINTS / 2;
//    FFT.sample_freq = 5000; // SystemCoreClock/(TIM_ARR*TIM_PSC);

//    FFT.freq = 50;
//    FFT.amplitude = 0;
//    FFT.phase = 0;
//}

/**
 * @brief  查找数组中的最大值所在的数组索引
 * @param  [in]
 *   @arg  *arr - 待查找数组
 *   @arg  len - 查找数组长度
 * @retval None
 */
//static int findMax_index(long *arr, int len)
//{
//    int i;
//    long max_val = arr[0];
//    int max_index = 0;

//    if (len <= 0)
//    {
//        return -1; /* 错误值 表示数组为空或非法大小 */
//    }
//    for (i = 1; i < len; i++)
//    { /* 遍历数组 */
//        if (arr[i] > max_val)
//        { /* 如果找到更大的值 */
//            max_val = arr[i];
//            max_index = i; /* 更新最大值及其索引 */
//        }
//    }
//    return max_index;
//}

/*获取FFT变换后的工频幅值和相位*/
// void fft_get_harmonic_data(void)
// {
//     signed short lX = 0, lY = 0;
//     float X = 0, Y = 0, Mag = 0;
//     unsigned short i;
//     for (i = 0; i < FFT_POINTS / 2; i++)
//     {
//         lX = (BufOutArray[i] >> 16);       // 提取实部高16位
//         lY = (BufOutArray[i] << 16) >> 16; // 提取虚部低16位

//         X = FFT_POINTS * ((float)lX) / 32768;
//         Y = FFT_POINTS * ((float)lY) / 32768;
//         Mag = sqrtf(X * X + Y * Y) * 1.0 / FFT_POINTS; ///;

//         if (i == 0)
//             lBufMagArray[i] = (unsigned long)(Mag * 32768); //
//         else
//             lBufMagArray[i] = (unsigned long)(Mag * 65536); //
//     }
// }
float harmonic[16] = {0};
float harmonicAvr[16] = {0};
float harmonicPre[16] = {0};
float harmonicSum[16] = {0};
void fft_measure_handle()
{
    uint16_t i = 0;
    static uint16_t count = 0;
	  static float harmonicSum2=0;
//	 for ( i=0;i<NUM_FFT;i++ )
//	 {
//         sin_tab[i]=sin(PI*2*i/NUM_FFT);
//		     cos_tab[i]=cos(PI*2*i/NUM_FFT);
//	 }
	
    for (i = 0; i < FFT_POINTS; i++)
    {
        ArrayR[i] = FFT.aADCxSavedData[0][i];
    }
    FFT_Deal(ArrayR, ArrayI);
		
    for (i = 1; i < 16; i=i+2)
    {
        harmonicSum[i] = harmonicSum[i] + harmonic[i] ;
    }
		if(++count==128)
		{
			count=0;
		  for(i=1;i<16;i=i+2) 
			{
			  harmonicAvr[i]= harmonicSum[i]/128.0;harmonicSum[i]=0;
			}
			
					for (i = 3; i < 16; i=i+2)
					{
						  harmonicPre[i]= harmonicAvr[i]* 1000/harmonicAvr[1];
							harmonicSum2 = harmonicSum2 + harmonicAvr[i] * harmonicAvr[i];
					}
					THDu.AVR = sqrt(harmonicSum2) * 1000 / harmonicAvr[1];
					harmonicSum2 = 0;
		}	
}

void FFT_GetADCData(void)
{
   static uint8_t number = 0;
    if (FFT.Getdataflag == 0)
    {
            FFT.aADCxSavedData[0][number] = ADC_data[0];
			  if(++number==64)
				{
					number=0;
                    FFT.Getdataflag = 0xff;
				}
    }
}

void FFT_Deal(float dataR[NUM_FFT], float dataI[NUM_FFT])
{
    int x0, x1, x2, x3, x4, x5, xx; // x6,x7
    int i, j, k, b, p, L;
    float TR, TI, temp;

    /********** following code invert sequence ************/
    for (i = 0; i < NUM_FFT; i++)
    {
        x0 = x1 = x2 = x3 = x4 = x5 = 0; //=x6
        x0 = i & 0x01;
        x1 = (i / 2) & 0x01;
        x2 = (i / 4) & 0x01;
        x3 = (i / 8) & 0x01;
        x4 = (i / 16) & 0x01;
        x5 = (i / 32) & 0x01; // x6=(i/64)&0x01;
                              //        x7=(i/128)&0x01;
        // xx=x0*64+x1*32+x2*16+x3*8+x4*4+x5*2+x6;
        xx = x0 * 32 + x1 * 16 + x2 * 8 + x3 * 4 + x4 * 2 + x5;
        dataI[xx] = dataR[i];
    }
    for (i = 0; i < NUM_FFT; i++)
    {
        dataR[i] = dataI[i];
        dataI[i] = 0;
    }

    /************** following code FFT *******************/
    for (L = 1; L <= Mi; L++)
    { /* for(1) */
        b = 1;
        i = L - 1;
        while (i > 0)
        {
            b = b * 2;
            i--;
        } /* b= 2^(L-1) */
        for (j = 0; j <= b - 1; j++) /* for (2) */
        {
            p = 1;
            i = Mi - L;
            while (i > 0) /* p=pow(2,7-L)*j; */
            {
                p = p * 2;
                i--;
            }
            p = p * j;
            for (k = j; k < NUM_FFT; k = k + 2 * b) /* for (3) */
            {
                TR = dataR[k];
                TI = dataI[k];
                temp = dataR[k + b];
                dataR[k] = dataR[k] + dataR[k + b] * cos_tab[p] + dataI[k + b] * sin_tab[p];
                dataI[k] = dataI[k] - dataR[k + b] * sin_tab[p] + dataI[k + b] * cos_tab[p];
                dataR[k + b] = TR - dataR[k + b] * cos_tab[p] - dataI[k + b] * sin_tab[p];
                dataI[k + b] = TI + temp * sin_tab[p] - dataI[k + b] * cos_tab[p];
            } /* END for (3) */
        } /* END for (2) */
    } /* END for (1) */
    for (i = 0; i < 16; i++)
    { /* 只需要 16 次以下的谐波进行分析 */
        harmonic[i] = sqrt(dataR[i] * dataR[i] + dataI[i] * dataI[i])*FFTFactor[i];
        harmonic[i] = harmonic[i] / 64;
    }
    harmonic[0] = harmonic[0] / 2;

} /* END FFT */
