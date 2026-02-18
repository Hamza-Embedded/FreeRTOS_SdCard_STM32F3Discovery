/**
 * @file GPIO.c
 * @brief GPIO configuration for SPI Loop back
 *
 * @details
 * - GPIO pins configuration is done
 * - Enabled GPIO clocks
 * - Initialized all pins of GPIOE for the LEDs matrix
 * - LED 5 is used for verification of loop back function
 *
 */


#include "GPIO.h"
#include "main.h"

void GPIO_Init(void)
{
	  GPIO_InitTypeDef GPIO_InitStruct = {0};

	  /* GPIO Ports Clock Enable */
	  __HAL_RCC_GPIOA_CLK_ENABLE();
	  __HAL_RCC_GPIOC_CLK_ENABLE();
	  __HAL_RCC_GPIOB_CLK_ENABLE();

	  /*Configure GPIO pin Output Level */
	  HAL_GPIO_WritePin(SPI1_CS_GPIO_Port, SPI1_CS_Pin, GPIO_PIN_SET);

	  /*Configure GPIO pin : SPI1_CS_Pin */
	  GPIO_InitStruct.Pin = SPI1_CS_Pin;
	  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	  GPIO_InitStruct.Pull = GPIO_PULLUP;
	  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	  HAL_GPIO_Init(SPI1_CS_GPIO_Port, &GPIO_InitStruct);

}
