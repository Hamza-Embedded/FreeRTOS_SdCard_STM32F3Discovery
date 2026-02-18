/**
 * @file system_interrupts.c
 * @brief Timer interrupt functions reference
 *
 * @details
 * Contains Timer Interrupt functions provided as a reference.
 * Can be used or modified for future interrupt implementations.
 *
 */


#include "system_interrupts.h"

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if (htim->Instance == TIM6)
  {
    HAL_IncTick();
  }
}
