#ifndef _FFT_H
#define _FFT_H

#define FFT_POINTS 64 // 采样点数

#define NUM_FFT (64) // 128 // Length of FFT to process
#define PI (3.1415926)
#define Mi (6)
typedef struct
{
    uint32_t aADCxSavedData[2][FFT_POINTS];
    //	  uint32_t aADCxSavedDataI[FFT_POINTS];
    unsigned char flag;       /* DMA数据搬运完成标志位 */
    unsigned short index[2];  /* 频率所在的fft数组索引 */
    unsigned short amplitude; /* 幅值 mV */
    float sample_freq;        /* 采样频率 根据奈奎斯特采样定理 待测频率需小于等于采样频率的1/2 */
    float freq;               /* 待测频率 hz */
    float phase;              /* 相位 ° */
    float THD[2];
    float SumTHD[2];
    uint8_t Getdataflag;
    float RealtimeTHD;

} STRUCT_FFT_TYPEDEF;


extern float harmonicAvr[16] ;


extern STRUCT_FFT_TYPEDEF FFT;
void fft_get_harmonic_data(void);
void fft_measure_handle(void);
void FFT_GetADCData(void);
void FFT_Deal(float dataR[NUM_FFT], float dataI[NUM_FFT]);
#endif
