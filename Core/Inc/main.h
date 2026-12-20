/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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
#define LED1_Pin GPIO_PIN_2
#define LED1_GPIO_Port GPIOE
#define Power_DO2_Pin GPIO_PIN_5
#define Power_DO2_GPIO_Port GPIOE
#define SS_LoRa_Pin GPIO_PIN_4
#define SS_LoRa_GPIO_Port GPIOA
#define SS_RaSH_Pin GPIO_PIN_4
#define SS_RaSH_GPIO_Port GPIOC
#define DIO0_LoRa_Pin GPIO_PIN_5
#define DIO0_LoRa_GPIO_Port GPIOC
#define DIO0_LoRa_EXTI_IRQn EXTI9_5_IRQn
#define DIO1_LoRa_Pin GPIO_PIN_0
#define DIO1_LoRa_GPIO_Port GPIOB
#define DIO1_LoRa_EXTI_IRQn EXTI0_IRQn
#define Reset_LoRa_Pin GPIO_PIN_1
#define Reset_LoRa_GPIO_Port GPIOB
#define DIO0_RaSH_Pin GPIO_PIN_2
#define DIO0_RaSH_GPIO_Port GPIOB
#define DIO0_RaSH_EXTI_IRQn EXTI2_IRQn
#define DIO1_RaSH_Pin GPIO_PIN_7
#define DIO1_RaSH_GPIO_Port GPIOE
#define DIO1_RaSH_EXTI_IRQn EXTI9_5_IRQn
#define Reset_RaSH_Pin GPIO_PIN_8
#define Reset_RaSH_GPIO_Port GPIOE
#define PWM_Pin GPIO_PIN_9
#define PWM_GPIO_Port GPIOE
#define DO1_Pin GPIO_PIN_10
#define DO1_GPIO_Port GPIOE
#define DO2_Pin GPIO_PIN_11
#define DO2_GPIO_Port GPIOE
#define DO3_Pin GPIO_PIN_12
#define DO3_GPIO_Port GPIOE
#define DO4_Pin GPIO_PIN_13
#define DO4_GPIO_Port GPIOE
#define DO5_Pin GPIO_PIN_14
#define DO5_GPIO_Port GPIOE
#define DO6_Pin GPIO_PIN_15
#define DO6_GPIO_Port GPIOE
#define DI12_Pin GPIO_PIN_8
#define DI12_GPIO_Port GPIOD
#define DI11_Pin GPIO_PIN_9
#define DI11_GPIO_Port GPIOD
#define DI10_Pin GPIO_PIN_10
#define DI10_GPIO_Port GPIOD
#define DI9_Pin GPIO_PIN_11
#define DI9_GPIO_Port GPIOD
#define DI8_Pin GPIO_PIN_12
#define DI8_GPIO_Port GPIOD
#define DI7_Pin GPIO_PIN_13
#define DI7_GPIO_Port GPIOD
#define DI6_Pin GPIO_PIN_14
#define DI6_GPIO_Port GPIOD
#define DI5_Pin GPIO_PIN_15
#define DI5_GPIO_Port GPIOD
#define CS_BMP280_Pin GPIO_PIN_15
#define CS_BMP280_GPIO_Port GPIOA
#define DO10_Pin GPIO_PIN_0
#define DO10_GPIO_Port GPIOD
#define DO9_Pin GPIO_PIN_1
#define DO9_GPIO_Port GPIOD
#define DO8_Pin GPIO_PIN_2
#define DO8_GPIO_Port GPIOD
#define DO7_Pin GPIO_PIN_3
#define DO7_GPIO_Port GPIOD
#define DI1_Pin GPIO_PIN_4
#define DI1_GPIO_Port GPIOD
#define DI2_Pin GPIO_PIN_5
#define DI2_GPIO_Port GPIOD
#define DI3_Pin GPIO_PIN_6
#define DI3_GPIO_Port GPIOD
#define DI4_Pin GPIO_PIN_7
#define DI4_GPIO_Port GPIOD
#define LED2_Pin GPIO_PIN_1
#define LED2_GPIO_Port GPIOE

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
