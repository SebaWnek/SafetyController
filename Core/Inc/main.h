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
#include "stm32c0xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */
extern I2C_HandleTypeDef hi2c1;
extern RTC_HandleTypeDef hrtc;
extern UART_HandleTypeDef huart1; // H7 UART handle
extern UART_HandleTypeDef huart2; // PC UART handle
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
#define UART_H7_TX_Pin GPIO_PIN_0
#define UART_H7_TX_GPIO_Port GPIOA
#define UART_H7_RX_Pin GPIO_PIN_1
#define UART_H7_RX_GPIO_Port GPIOA
#define UART_PC_TX_Pin GPIO_PIN_2
#define UART_PC_TX_GPIO_Port GPIOA
#define UART_PC_RX_Pin GPIO_PIN_3
#define UART_PC_RX_GPIO_Port GPIOA
#define LED_Pin GPIO_PIN_4
#define LED_GPIO_Port GPIOA
#define RELAY_Pin GPIO_PIN_5
#define RELAY_GPIO_Port GPIOA
#define H7_ALARM_Pin GPIO_PIN_6
#define H7_ALARM_GPIO_Port GPIOA
#define H7_ALARM_EXTI_IRQn EXTI4_15_IRQn
#define G4_ALARM_Pin GPIO_PIN_7
#define G4_ALARM_GPIO_Port GPIOA
#define G4_ALARM_EXTI_IRQn EXTI4_15_IRQn
#define E_STOP_Pin GPIO_PIN_8
#define E_STOP_GPIO_Port GPIOA
#define E_STOP_EXTI_IRQn EXTI4_15_IRQn
#define DC24V_PRESENT_Pin GPIO_PIN_11
#define DC24V_PRESENT_GPIO_Port GPIOA
#define DC24V_PRESENT_EXTI_IRQn EXTI4_15_IRQn
#define AC230V_PRESENT_Pin GPIO_PIN_12
#define AC230V_PRESENT_GPIO_Port GPIOA
#define AC230V_PRESENT_EXTI_IRQn EXTI4_15_IRQn

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
