/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    gpio.c
  * @brief   This file provides code for the configuration
  *          of all used GPIO pins.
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

/* Includes ------------------------------------------------------------------*/
#include "gpio.h"

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/*----------------------------------------------------------------------------*/
/* Configure GPIO                                                             */
/*----------------------------------------------------------------------------*/
/* USER CODE BEGIN 1 */

/* USER CODE END 1 */

/** Configure pins as
        * Analog
        * Input
        * Output
        * EVENT_OUT
        * EXTI
*/
void MX_GPIO_Init(void)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOE, LED1_Pin|Reset_RaSH_Pin|LED2_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOE, Power_DO2_Pin|PWM_Pin|DO1_Pin|DO2_Pin
                          |DO3_Pin|DO4_Pin|DO5_Pin|DO6_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, SS_LoRa_Pin|CS_BMP280_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(SS_RaSH_GPIO_Port, SS_RaSH_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(Reset_LoRa_GPIO_Port, Reset_LoRa_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, DO10_Pin|DO9_Pin|DO8_Pin|DO7_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : LED1_Pin Power_DO2_Pin PWM_Pin DO1_Pin
                           DO2_Pin DO3_Pin DO4_Pin DO5_Pin
                           DO6_Pin LED2_Pin */
  GPIO_InitStruct.Pin = LED1_Pin|Power_DO2_Pin|PWM_Pin|DO1_Pin
                          |DO2_Pin|DO3_Pin|DO4_Pin|DO5_Pin
                          |DO6_Pin|LED2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pins : SS_LoRa_Pin CS_BMP280_Pin */
  GPIO_InitStruct.Pin = SS_LoRa_Pin|CS_BMP280_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_MEDIUM;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : SS_RaSH_Pin */
  GPIO_InitStruct.Pin = SS_RaSH_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(SS_RaSH_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : DIO0_LoRa_Pin */
  GPIO_InitStruct.Pin = DIO0_LoRa_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(DIO0_LoRa_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : DIO1_LoRa_Pin DIO0_RaSH_Pin */
  GPIO_InitStruct.Pin = DIO1_LoRa_Pin|DIO0_RaSH_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : Reset_LoRa_Pin */
  GPIO_InitStruct.Pin = Reset_LoRa_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(Reset_LoRa_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : DIO1_RaSH_Pin */
  GPIO_InitStruct.Pin = DIO1_RaSH_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(DIO1_RaSH_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : Reset_RaSH_Pin */
  GPIO_InitStruct.Pin = Reset_RaSH_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(Reset_RaSH_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : DI12_Pin DI11_Pin DI10_Pin DI9_Pin
                           DI8_Pin DI7_Pin DI6_Pin DI5_Pin
                           DI1_Pin DI2_Pin DI3_Pin DI4_Pin */
  GPIO_InitStruct.Pin = DI12_Pin|DI11_Pin|DI10_Pin|DI9_Pin
                          |DI8_Pin|DI7_Pin|DI6_Pin|DI5_Pin
                          |DI1_Pin|DI2_Pin|DI3_Pin|DI4_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /*Configure GPIO pins : DO10_Pin DO9_Pin DO8_Pin DO7_Pin */
  GPIO_InitStruct.Pin = DO10_Pin|DO9_Pin|DO8_Pin|DO7_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI0_IRQn, 6, 0);
  HAL_NVIC_EnableIRQ(EXTI0_IRQn);

  HAL_NVIC_SetPriority(EXTI2_IRQn, 6, 0);
  HAL_NVIC_EnableIRQ(EXTI2_IRQn);

  HAL_NVIC_SetPriority(EXTI9_5_IRQn, 6, 0);
  HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);

}

/* USER CODE BEGIN 2 */

/* USER CODE END 2 */
