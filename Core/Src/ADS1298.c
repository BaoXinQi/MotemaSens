
#include "ADS1298.h"
#include "main.h"

extern SPI_HandleTypeDef hspi2;

uint8_t     LostSamples;        // Indica che dei campioni sono stati persi
uint8_t		RxSPIInProg;
uint8_t		ReceiveComplete;
uint8_t		NumSPIRunning = 0;
uint8_t		DeviceConfig = 0;
uint8_t 	CountHoldSwCtr = 0;
uint8_t		CountFreezeCtr = 0;
uint8_t		FilterArtifact = 0;
uint8_t 	ImpCheckCh = 255;
uint8_t		Time2ChangeChan = 0;
uint8_t		HiPassCoeff = HPF_COEFF_STD;

uint8_t		Buffer[27];

uint32_t 	TestVal = 0;

uint8_t 	PosChanInBuf[8] = {3, 6, 9, 12, 15, 18, 21, 24};
const uint8_t	ImpCheckChActCh[16] = {0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80};

// -------------------------------------------------------
// Funzione che scrive e legge un byte sulla SPI2
//


uint8_t RWSPI(uint8_t Data)
{
	uint8_t DataRx;
	HAL_SPI_TransmitReceive(&hspi2, &Data, &DataRx, 1, 1000);
	return DataRx;
}


// -------------------------------------------------------
// Funzione che configura gli ADS1298
//
void Init_ADS1298(uint8_t Gain)
{

	//Reset ADS1298
	HAL_Delay(5);
	Send_SPI(RESET_ADS1298);		// Comando di Reset
	HAL_Delay(5);

	Send_SPI(SDATAC);     			// Comando SDATAC, stop continuos mode
	HAL_Delay(1);
	WREG(CONFIG3, 0xCC);       	// Scrive sul registro CONFIG3: Riferimento interno, si DRL
	WREG(RLD_SENSEN, 0x00);		// No electrodes feeds the DRL
	WREG(RLD_SENSEP, 0x00);		// No electrodes feeds the DRL

	switch(Gain)
	{
		case 12:
			ConfigInputs(0x60);     // Gain = 12, Ingressi dagli elettrodi
			break;

		case 8:
			ConfigInputs(0x50);     // Gain = 8, Ingressi dagli elettrodi
			break;

		case 6:
			ConfigInputs(0x00);     // Gain = 6, Ingressi dagli elettrodi
			break;

		case 4:
			ConfigInputs(0x40);     // Gain = 4, Ingressi dagli elettrodi
			break;

		case 2:
			ConfigInputs(0x20);     // Gain = 2, Ingressi dagli elettrodi
			break;

		default:
			ConfigInputs(0x50);     // Gain = 8, Ingressi dagli elettrodi
			break;
	}

}


// -------------------------------------------------------
// Funzione che imposta la frequenza di campionamento e fa partire l'acquisizione
//
void Config_ADS1298_Start(uint8_t Smpfreq)
{
    uint8_t ComByte;

    SampleCounter = 0;

    TestVal = 0;


#ifdef HI_RES_MODE
	switch (Smpfreq)
	{
		case 5:         // 16000 Hz
			ComByte = 0x81;
			break;
		case 4:         // 8000 Hz
			ComByte = 0x82;
			break;
		case 3:         // 4000 Hz
			ComByte = 0x83;
			break;
		case 2:         // 2000 Hz
			ComByte = 0x84;
			break;
		case 1:         // 1000 Hz
			ComByte = 0x85;
			break;
		case 0:         // 500 Hz
			ComByte = 0x86;
			break;
		default:
			ComByte = 0x86;
			break;
	}
#else
	switch (Smpfreq)
	{
		case 5:			// 16000 Hz
			ComByte = 0x00;
			break;
		case 4:			// 8000 Hz
			ComByte = 0x01;
			break;
		case 3:			// 4000 Hz
			ComByte = 0x02;
			break;
		case 2:			// 2000 Hz
			ComByte = 0x03;
			break;
		case 1:			// 1000 Hz
			ComByte = 0x04;
			break;
		case 0:			// 500 Hz
			ComByte = 0x05;
			break;
		default:
			ComByte = 0x05;
			break;
	}
#endif

	WREG(0x44, 0x00);	// Disabilita pull-up e pull-down a fDR/4
	WREG(0x4F, 0x00);	// Disabilita il Lead-OFF su tutti gli ingressi positivi


	Send_Config(ComByte);
	Send_SPI(RDATAC);		// Comando RDATAC, start continous mode
	Send_SPI(START);     	// START command

	RxSPIInProg = 0;
	ReceiveComplete = 0;
}

// -------------------------------------------------------
// Funzione che ferma l'acquisizione
//
void Stop_ADS1298(void)
{
	uint32_t Timeout;

	Timeout = Milliseconds + 5;
	// Wait the end of the current data transfer to stop the conversions
	while(RxSPIInProg)
	{
		if(Milliseconds >= Timeout)
		{
			RxSPIInProg = 0;
			SET_CS;
		}
	}
	Send_SPI(SDATAC);     	// Comando SDATAC, stop continuos mode
	Send_SPI(STOP_COMM);    // Stop command

}


// -------------------------------------------------------
// Funzione che scrive un registro del ADS1298 su SPI1
//
void WREG(char Reg, char Val)
{
	RES_CS;		// Abilita l'ADS1298
    RWSPI(Reg);
    RWSPI(0x00);
    RWSPI(Val);
SET_CS;		// Disabilita l'ADS1289
}

// -------------------------------------------------------
// Funzione che invia un byte al ADS1298 sulla SPI1
//
void Send_SPI(char Code)
{
	RES_CS;		// Abilita l'ADS1298
    RWSPI(Code);
    SET_CS;		// Disabilita l'ADS1289
}

// -------------------------------------------------------
// Funzione che invia i valori del registro CONFIG1 di configurazione al ADS1298 su SPI1
//
void Send_Config(char Config)
{
	RES_CS;		// Abilita i primI 4 ADS1298
    RWSPI(0x41);
    RWSPI(0x00);
    RWSPI(Config); // Mantiene il clock in uscita solo su questo ADS1298
    SET_CS;		// Disabilita il primI 4 ADS1289
}

// -------------------------------------------------------
// Funzione che configura gli ingressi del ADS1298 su SPI1
//
void ConfigInputs(char ChSet)
{

	RES_CS;		// Abilita i primI 4 ADS1298
	RWSPI(0x45);	// Scrive Comando di scrittura sulla SPI5
    RWSPI(0x07);	// Scrittura di 8 byte
    RWSPI(ChSet);	// Scrive sul registro CH1SET
    RWSPI(ChSet);	// Scrive sul registro CH2SET
    RWSPI(ChSet);	// Scrive sul registro CH3SET
    RWSPI(ChSet);	// Scrive sul registro CH4SET
    RWSPI(ChSet);	// Scrive sul registro CH5SET
    RWSPI(ChSet);	// Scrive sul registro CH6SET
    RWSPI(ChSet);	// Scrive sul registro CH7SET
    RWSPI(ChSet);	// Scrive sul registro CH8SET
    SET_CS;		// Disabilita il primI 4 ADS1289

}

// -------------------------------------------------------
// Funzione che legge un campione dai i canali attivi
//
void OneSampleFromAll(void)
{

	// Prima di ottenere un nuovo campione sistema la scrittura nel buffer del campione precedente
	if(ReceiveComplete > 0)
	{
		WrPtr2 = WrPtr + (MAX_CH * 2);

		// ACC1
		Buff[WrPtr2++] = (uint8_t)SampleCounter;
		Buff[WrPtr2++] = (uint8_t)(SampleCounter >> 8);

		WrPtr += OneSampleBlock;
		if(WrPtr >= RealBuffSize)
			WrPtr = 0;

		Byte2Send += OneSampleBlock;
	}

	// Incrementa il contatore dei campioni
	SampleCounter++;

	// Azzera il flag di ricezione dei dati completata
	ReceiveComplete = 0;

	TestVal++;

	// Se il prossimo campionamento fa sovrascrivere dati non campiona
	if(Byte2Send >= (RealBuffSize-OneSampleBlock))
	{
		WrPtr = 0;
		RdPtr = Buff;
		Byte2Send = 0;
		BuffFullCounter = 0;
		TransferInProg = 0;
		return;
	}

	WrPtr1 = WrPtr;
	RES_CS;

	// Fa partire la lettura dei dati in DMA in parallelo sui due bus SPI
	RxSPIInProg = 1;
	Start_IT_DMA_ADC(&hspi2, Buffer, 27);
}


// ------------------------------------------------------------------------ //
// Funzione che fa partire il DMA per leggere i campioni da un ADC
//
void Start_IT_DMA_ADC(SPI_HandleTypeDef *hspi, uint8_t *pData, uint16_t Size)
{
	static uint8_t Temp = 0;

    hspi->pTxBuffPtr  = (uint8_t*)&Temp;
    hspi->TxXferSize  = Size;
    hspi->TxXferCount = Size;

    hspi->pRxBuffPtr  = (uint8_t*)pData;
    hspi->RxXferSize  = Size;
    hspi->RxXferCount = Size;

    /*Init field not used in handle to zero */
    hspi->RxISR = 0;
    hspi->TxISR = 0;

	/* Set the SPI RxDMA transfer complete callback */
	hspi->hdmarx->XferCpltCallback = DMATransmitCpltSPI;

	/* Set the SPI RxDMA transfer complete callback */
	hspi->hdmatx->XferCpltCallback = NULL;

	/* Enable the Rx DMA Channel */
	HAL_DMA_Start_IT(hspi->hdmarx, (uint32_t)&hspi->Instance->DR, (uint32_t)hspi->pRxBuffPtr, hspi->RxXferCount);

    /* Enable Rx DMA Request */
    SET_BIT(hspi->Instance->CR2, SPI_CR2_RXDMAEN);

    /* Enable the Tx DMA Channel */
    HAL_DMA_Start_IT(hspi->hdmatx, (uint32_t)hspi->pTxBuffPtr, (uint32_t)&hspi->Instance->DR, hspi->TxXferCount);

    /* Enable Tx DMA Request */
    SET_BIT(hspi->Instance->CR2, SPI_CR2_TXDMAEN);
}

// ------------------------------------------------------------------------ //
// Completato il trasferimento in DMA arriva qui per organizzare e copiare
// i dati ricevuti nei buffer verso MicroZed o SD card
//
void DMATransmitCpltSPI(DMA_HandleTypeDef *hdma)
{
	uint16_t Ind, Chan;
	SamplesADS1298 Samp;
	int32_t Temp;
	static int32_t FirstRun = 1;

	// Disattiva il CS
	SET_CS;
	RxSPIInProg = 0;

	for(Chan=0;Chan<MAX_CH;Chan++)
	{
		// In modalit� di test manda un valore crescente uguale per ogni canale
		if(DebugMode == 1)
		{
			Samp.d32 = TestVal;

			Buff[WrPtr1++] = Samp.b[1];
			Buff[WrPtr1++] = Samp.b[0];
		}
		else
		{
			// Posizione del prossimo campione nel buffer
			Ind = PosChanInBuf[Chan];

			if((Buffer[Ind] & 0x80) != 0)
				Samp.b[3] = 0xFF;
			else
				Samp.b[3] = 0x00;

			Samp.b[2] = Buffer[Ind++];
			Samp.b[1] = Buffer[Ind++];
			Samp.b[0] = Buffer[Ind];
			Samp.d32 = Samp.d32 / 8; //>> NUM_SHIFT_GAIN_ADS;
		}

		if(FirstRun == 1)
		{
			ExpAverage[Chan] = Samp.d32;
		}

		// Hi pass Filter
		// Remove the exponential moving average
		Temp = Samp.d32 - ExpAverage[Chan];
		Samp.d32 -= ExpAverage[Chan];
		ExpAverage[Chan] += (Temp >> HiPassCoeff);

		if(Samp.d32 > 32767)
		{
			Buff[WrPtr1++] = 0xFF;
			Buff[WrPtr1++] = 0x7F;
		}
		else
		{
			if(Samp.d32 < -32768)
			{
				Buff[WrPtr1++] = 0x00;
				Buff[WrPtr1++] = 0x80;
			}
			else
			{
				Buff[WrPtr1++] = Samp.b[0];
				Buff[WrPtr1++] = Samp.b[1];
			}
		}
	}

	FirstRun = 0;
	ReceiveComplete++;
}
