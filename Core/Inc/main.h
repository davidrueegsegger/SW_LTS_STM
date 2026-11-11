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

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define LED_STM_Pin GPIO_PIN_0
#define LED_STM_GPIO_Port GPIOB
#define CLR_DATA_Pin GPIO_PIN_1
#define CLR_DATA_GPIO_Port GPIOB
#define READ_Pin GPIO_PIN_10
#define READ_GPIO_Port GPIOB
#define LASER_ON_Pin GPIO_PIN_7
#define LASER_ON_GPIO_Port GPIOC
#define SWO_Pin GPIO_PIN_12
#define SWO_GPIO_Port GPIOA
#define DATA_RDY_Pin GPIO_PIN_3
#define DATA_RDY_GPIO_Port GPIOB
#define SHUTTER_Pin GPIO_PIN_4
#define SHUTTER_GPIO_Port GPIOB
#define CLR_PIX_Pin GPIO_PIN_5
#define CLR_PIX_GPIO_Port GPIOB
#define SWITCH_Pin GPIO_PIN_6
#define SWITCH_GPIO_Port GPIOB
#define SWITCH_EXTI_IRQn EXTI9_5_IRQn

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
