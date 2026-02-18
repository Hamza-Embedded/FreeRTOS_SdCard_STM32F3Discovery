#include "SPI.h"

/* SPI1 handle */
SPI_HandleTypeDef hspi1;

/* SPI1 mutex */
osMutexId_t xSPIMutex;

/* Initialize SPI1 (for SD card) */
void SPI1_Init(void)
{
    hspi1.Instance = SPI1;
    hspi1.Init.Mode = SPI_MODE_MASTER;
    hspi1.Init.Direction = SPI_DIRECTION_2LINES;
    hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
    hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
    hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
    hspi1.Init.NSS = SPI_NSS_SOFT;
    hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_256;
    hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
    hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
    hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
    hspi1.Init.NSSPMode = SPI_NSS_PULSE_DISABLE; // important for SD

    if (HAL_SPI_Init(&hspi1) != HAL_OK)
    {
        Error_Handler();
    }

    /* Create FreeRTOS mutex for SPI1 */
    const osMutexAttr_t mutex_attr = { .name = "SPIMutex" };
    xSPIMutex = osMutexNew(&mutex_attr);
}

/* FreeRTOS-safe SPI transmit/receive for SD card */
HAL_StatusTypeDef SD_SPI_TransmitReceive(uint8_t *tx, uint8_t *rx, uint16_t len)
{
    HAL_StatusTypeDef status;

    osMutexAcquire(xSPIMutex, osWaitForever);  // lock SPI1
    status = HAL_SPI_TransmitReceive(&hspi1, tx, rx, len, HAL_MAX_DELAY);
    osMutexRelease(xSPIMutex);                 // unlock SPI1

    return status;
}
