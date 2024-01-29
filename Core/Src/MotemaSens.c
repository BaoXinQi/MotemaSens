/*
 * MotemaSens.c
 *
 *  Created on: Jan 29, 2024
 *      Author: PC Enrico
 */

#include "main.h"

void InitMotemaSens(void)
{
	HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, 1);

	HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, 1);

	HAL_GPIO_WritePin(LED3_GPIO_Port, LED3_Pin, 1);

}


void MainLoop(void)
{

}
