/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define MOD_BT_Pin GPIO_PIN_13
#define MOD_BT_GPIO_Port GPIOC
#define RES_BT_Pin GPIO_PIN_14
#define RES_BT_GPIO_Port GPIOC
#define SW_Pin GPIO_PIN_15
#define SW_GPIO_Port GPIOC
#define DRDY_Pin GPIO_PIN_0
#define DRDY_GPIO_Port GPIOC
#define DRDY_EXTI_IRQn EXTI0_IRQn
#define POW_AN_Pin GPIO_PIN_1
#define POW_AN_GPIO_Port GPIOC
#define CS_ADS_Pin GPIO_PIN_2
#define CS_ADS_GPIO_Port GPIOC
#define CARD_PR_Pin GPIO_PIN_3
#define CARD_PR_GPIO_Port GPIOC
#define GPIO1_Pin GPIO_PIN_4
#define GPIO1_GPIO_Port GPIOA
#define GPIO2_Pin GPIO_PIN_5
#define GPIO2_GPIO_Port GPIOA
#define GPIO3_Pin GPIO_PIN_6
#define GPIO3_GPIO_Port GPIOA
#define GPIO4_Pin GPIO_PIN_7
#define GPIO4_GPIO_Port GPIOA
#define LED3_Pin GPIO_PIN_4
#define LED3_GPIO_Port GPIOC
#define LED2_Pin GPIO_PIN_5
#define LED2_GPIO_Port GPIOC
#define LED1_Pin GPIO_PIN_10
#define LED1_GPIO_Port GPIOB
#define GPIO7_Pin GPIO_PIN_7
#define GPIO7_GPIO_Port GPIOC
#define GPIO6_Pin GPIO_PIN_9
#define GPIO6_GPIO_Port GPIOA
#define GPIO5_Pin GPIO_PIN_10
#define GPIO5_GPIO_Port GPIOA

/* USER CODE BEGIN Private defines */

#define	BUFF_SIZE		99000
#define MAX_CH			8

#define LED1_ON 	HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, 1)
#define LED1_OFF 	HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, 0)

#define LED2_ON 	HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, 1)
#define LED2_OFF 	HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, 0)

#define LED3_ON 	HAL_GPIO_WritePin(LED3_GPIO_Port, LED3_Pin, 1)
#define LED3_OFF 	HAL_GPIO_WritePin(LED3_GPIO_Port, LED3_Pin, 0)

#define AN_POW_ON	HAL_GPIO_WritePin(POW_AN_GPIO_Port, POW_AN_Pin, 1)
#define AN_POW_OFF	HAL_GPIO_WritePin(POW_AN_GPIO_Port, POW_AN_Pin, 0)

#define SET_CS 		HAL_GPIO_WritePin(CS_ADS_GPIO_Port, CS_ADS_Pin, 1)
#define RES_CS 		HAL_GPIO_WritePin(CS_ADS_GPIO_Port, CS_ADS_Pin, 0)

#define AUDIO_ON 	HAL_GPIO_WritePin(GPIO5_GPIO_Port, GPIO5_Pin, 1)
#define AUDIO_OFF 	HAL_GPIO_WritePin(GPIO5_GPIO_Port, GPIO5_Pin, 0)

extern uint8_t		Buff[BUFF_SIZE];
extern uint32_t	WrPtr;              	// Writing buffer pointer
extern uint32_t	WrPtr1;
extern uint32_t	WrPtr2;
extern uint8_t	*RdPtr;					// Reading buffer pointer
extern uint32_t	Byte2Send;
extern uint32_t	OneSampleBlock;			// Number of bytes per each sample
extern uint32_t	RealBuffSize;
extern uint32_t	BuffFullCounter;
extern uint8_t		TransferInProg;
extern volatile uint32_t Milliseconds;
extern uint32_t		SampleCounter;
extern uint8_t		NewCTRLByte;
extern uint8_t 		ControlByte;
extern uint8_t		DebugMode;
extern int32_t		ExpAverage[MAX_CH];

void InitMotemaSens(void);
void MainLoop(void);
void SendFirmVOnUSB(void);
void CheckCTRLByte(void);

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
