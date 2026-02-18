/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
#include "main.h"
#include "cmsis_os.h"
#include "fatfs.h"

#include "SystemClock.h"
#include "GPIO.h"
#include "I2C.h"
#include "SPI.h"
#include "app_tasks.h"
#include "UART.h"
#include "system_interrupts.h"



#include <stdio.h>
#include <string.h>
#include <stdarg.h>



int main(void)
{


  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* Configure the system clock */
  SystemClock_Config();



  /* Initialize all configured peripherals */
  GPIO_Init();
  MX_USART2_UART_Init();
  SPI1_Init();

  MX_USART1_UART_Init();

  myprintf("UART works before RTOS!\r\n");

  osKernelInitialize();

  UART_InitMutex();
  App_Init();
  osKernelStart();
  while (1)
  {

  }
}


void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT

void assert_failed(uint8_t *file, uint32_t line)
{

}
#endif /* USE_FULL_ASSERT */
