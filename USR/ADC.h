#ifndef _adc_H
#define _adc_H

#define ADC_NUM 4 // ADC要采样总数

#define ADCPOINT 64 // 每个周期转换次数
extern u16 ADC_data[ADC_NUM];

void ADC_init(void);
void ADC_Configuration(void);
void ADC_GPIO_Configuration(void);
void DMA_Configuration(void);
void SelectChannel_ADC(uint8_t Channel);
void ADC_init_FLOATING(void);
#endif
