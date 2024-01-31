/* 
 * File:   ADS1298.h
 * Author: Enrico
 *
 * Created on 11 giugno 2013, 18.42
 */

#ifndef ADS1298_H
#define	ADS1298_H

#include "stm32f4xx_hal.h"

#define		MULTIPLEADS1298

#define     HI_RES_MODE

#define		NUM_SHIFT_GAIN_ADS	3

#define		DEFAULT_GAIN_24		2		// Guadagno di default per l'ADS1298 se a 24 bit
#define		DEFAULT_GAIN_16		8		// Guadagno di default per l'ADS1298 se a 16 bit

#define		HPF_COEFF_STD		3		// Number of right shift for the exponential average in EMG mode


// Definition of commands and register of the ADS1298
#define     RESET_ADS1298       0x06
#define     START               0x08
#define     RDATAC              0x10
#define     SDATAC              0x11
#define     STOP_COMM           0x0A

#define     CONFIG1             0x41
#define     CONFIG2             0x42
#define     CONFIG3             0x43
#define     CONFIG4             0x57

#define     RLD_SENSEP          0x4D
#define     RLD_SENSEN          0x5E

#define     LOFF                0x44
#define     LOFF_SENSEP         0x4F
#define     LOFF_SENSEN         0x50

#define     LOFF_SENSEP_READ    0x2F
#define     LOFF_SENSEN_READ    0x30

#define     CH1SET              0x45

#define     GPIOREG             0x54

typedef union
{
	int32_t d32;
	uint8_t b[4];
}SamplesADS1298;


extern uint32_t	WrPtr1;
extern uint32_t	WrPtr2;
extern uint32_t	WrPtr3;
extern uint8_t Time2ChangeChan;

void Init_ADS1298(uint8_t Gain);
void Config_ADS1298_Start(uint8_t Smpfreq);
void Stop_ADS1298(void);
void WREG(char Reg, char Val);
void Send_SPI(char Code);
void Send_Config(char Config);
void ConfigInputs(char ChSet);
void OneSampleFromAll();
void Start_IT_DMA_ADC(SPI_HandleTypeDef *hspi, uint8_t *pData, uint16_t Size);
void DMATransmitCpltSPI(DMA_HandleTypeDef *hdma);
#endif	/* ADS1298_H */


