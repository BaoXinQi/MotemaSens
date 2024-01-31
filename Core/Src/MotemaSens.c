/*
 * MotemaSens.c
 *
 *  Created on: Jan 29, 2024
 *      Author: PC Enrico
 *
 * Firmware description:
 *
 * v1.00	January 2024	First firmware version
 *
 * v1.01	January 2024	Added the USB communication, check of the control byte and sending of the Firmware version on USB
 *
 * v1.02	January 2024	Added the communication with the ADS1298, writing and reading from the Main buffer send data on USB
 *
 * v1.03	January 2024	Changed the settings of gain and filtering, added the firmware upgrade from USB
 *
 * v1.04	January 2024	Set the HPF at startup to get the first sample for each channel
 */

#include "main.h"
#include "usb_device.h"
#include "usbd_cdc_if.h"
#include "ads1298.h"

uint8_t		Buff[BUFF_SIZE];
uint32_t	WrPtr = 0;              	// Writing buffer pointer
uint32_t	WrPtr1;
uint32_t	WrPtr2;
uint8_t		*RdPtr;						// Reading buffer pointer
uint32_t	Byte2Send = 0;          	// Number of byte to send
uint32_t	OneSampleBlock;				// Number of bytes per each sample
uint32_t	BlockSize;					// Size of data blocks to send on USB, should be a multiple of OneSampleBlock
uint32_t	RealBuffSize;				// Real size of the buffer, should be a multiple of OneSampleBlock and BlockSize
volatile uint32_t Milliseconds = 0;
uint32_t	BuffFullCounter = 0;		// Counter of sample lost
uint8_t		TransferInProg = 0;
uint8_t		DebugMode = 0;
int32_t		ExpAverage[MAX_CH] = {0};

uint32_t	SampleCounter = 0;
uint8_t     NewCTRLByte;            	// Flag, a new control Byte has been received from USB
uint8_t     SendFirmVersOnUSB;        	// Flag, indicating if a message with the firmware version has to be sent on USB
uint8_t		ControlByte;            	// Byte received from USB


const char      FirmVersion[]    = "\r\nMotemaSens Firmware v1.04";

void InitMotemaSens(void)
{
	LED1_ON;
	AUDIO_ON;
	AN_POW_ON;
}


void MainLoop(void)
{
	uint8_t ErrorFlag = 0;

    if(SendFirmVersOnUSB)
    {
        SendFirmVOnUSB();
    	SendFirmVersOnUSB = 0;
    }

    if(NewCTRLByte)
    {
        CheckCTRLByte();
        NewCTRLByte = 0;
    }

	// If there are some data to send
	if(Byte2Send > BlockSize)
	{
		ErrorFlag =  CDC_Transmit_FS(RdPtr, BlockSize);

		if(ErrorFlag != USBD_OK)
		{
			while(1);
		}
		else
		{
			Byte2Send -= BlockSize;
			RdPtr += BlockSize;
			if(RdPtr >= Buff+RealBuffSize)
				RdPtr = Buff;
		}
	}
}

// ------------------------------------------------------------------------- //
// - Send the message with the firmware version on USB
// ------------------------------------------------------------------------- //
void SendFirmVOnUSB(void)
{
	CDC_Transmit_FS((uint8_t*) FirmVersion, sizeof(FirmVersion));

    return;
}

// ------------------------------------------------------------------------- //
// - Check the control byte received and manage the command received
// ------------------------------------------------------------------------- //
void CheckCTRLByte(void)
{

	// Check the USBCTRL bit che abilita il campionamento e l'invio tramite seriale
    if(0x80 & ControlByte)
    {

    	OneSampleBlock = MAX_CH * 2 + 2;
    	BlockSize = OneSampleBlock * 100;
    	RealBuffSize = BlockSize * 55;

    	if((ControlByte & 0x01) == 1)
    	{
    		LED2_ON;
    		SampleCounter = 0;
    		Init_ADS1298(2);
    		Config_ADS1298_Start(2);			// Fa partire il campionamento
    		HAL_NVIC_EnableIRQ(EXTI0_IRQn);		// e attiva interrupt
    	}
    	else
    	{
    		Stop_ADS1298();						// Interrompe il campionamento
    		HAL_NVIC_DisableIRQ(EXTI0_IRQn);	// e disattiva interrupt
    		LED2_OFF;
    	}

    }
    else
    {
        // Check if a command for firmware upgrade has been received
        if(ControlByte == 0x7F)	// Command byte for Bootloader
        {
    		*((unsigned long *)0x2001BFF0) = 0xDEADBEEF;

    		HAL_Delay(1000);

    		NVIC_SystemReset();
        }

        // Check if a request of the firmware version has been received
        if(ControlByte == 0x08)
        	SendFirmVersOnUSB = 1;
    }

    // Reset the pointers
    WrPtr = 0;
    RdPtr = Buff;
    Byte2Send = 0;
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	if(GPIO_Pin == GPIO_PIN_0)
	{
		OneSampleFromAll();
	}
}
