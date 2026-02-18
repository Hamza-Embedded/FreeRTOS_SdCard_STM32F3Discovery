/**
 *  @file DMA.c
 *  @brief DMA 1 Configuration
 *
 *  @details This file contains the configuration of DMA 1 for 2 channels.
 *
 *
 *
 *
 */

#include "DMA.h"


void DMA_Init(void)
{
    /* DMA controller clock enable */
    __HAL_RCC_DMA1_CLK_ENABLE();

    /* DMA interrupt init */
    HAL_NVIC_SetPriority(DMA1_Channel4_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(DMA1_Channel4_IRQn);

    HAL_NVIC_SetPriority(DMA1_Channel5_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(DMA1_Channel5_IRQn);
}
