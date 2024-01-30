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
 */

#include "main.h"
#include "usb_device.h"
#include "usbd_cdc_if.h"

uint32_t	WrPtr = 0;              	// Writing buffer pointer
uint32_t	RdPtr = 0;					// Reading buffer pointer
uint32_t	Byte2Send = 0;          	// Number of byte to send

uint8_t     NewCTRLByte;            	// Flag, a new control Byte has been received from USB
uint8_t     SendFirmVersOnUSB;        	// Flag, indicating if a message with the firmware version has to be sent on USB
uint8_t		ControlByte;            	// Byte received from USB


const char      FirmVersion[]    = "\r\nMotemaSens Firmware v1.01";

void InitMotemaSens(void)
{
	HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, 1);
	HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, 1);
	HAL_GPIO_WritePin(LED3_GPIO_Port, LED3_Pin, 1);

	HAL_GPIO_WritePin(POW_AN_GPIO_Port, POW_AN_Pin, 1);
}


void MainLoop(void)
{

    if(SendFirmVersOnUSB)
        SendFirmVOnUSB();

    if(NewCTRLByte)
        CheckCTRLByte();

}

// ------------------------------------------------------------------------- //
// - Send the message with the firmware version on USB
// ------------------------------------------------------------------------- //
void SendFirmVOnUSB(void)
{

	CDC_Transmit_FS((uint8_t*) FirmVersion, sizeof(FirmVersion));
	SendFirmVersOnUSB = 0;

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

    	if((ControlByte & 0x01) == 1)
    	{
    		// TODO: Start sampling and transfer data
    	}
    	else
    	{
    		// TODO: Stop sampling
    	}

    }
    else
    {
        // Check if a command for firmware upgrade has been received
        if(ControlByte == 0x7F)	// Command byte for Bootloader
        {
    		*((unsigned long *)0x20003FF4) = 0xDEADBEEF;

    		HAL_Delay(1000);

    		NVIC_SystemReset();
        }

        // Check if a request of the firmware version has been received
        if(ControlByte == 0x08)
        	SendFirmVersOnUSB = 1;
    }

    // Reset the pointers
    WrPtr = 0;
    RdPtr = 0;
    Byte2Send = 0;

    // The control Byte has been receved and managed
    NewCTRLByte = 0;

}
