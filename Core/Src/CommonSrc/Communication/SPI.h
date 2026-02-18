#ifndef __SPI_H
#define __SPI_H

#include "main.h"
#include "cmsis_os2.h"
#include "stm32f3xx_hal.h"

/* SPI1 handle */
extern SPI_HandleTypeDef hspi1;

/* FreeRTOS mutex for SD card SPI1 */
extern osMutexId_t xSPIMutex;

/* Function prototypes */
void SPI1_Init(void);

/* FreeRTOS-safe SPI transmit/receive for SD card */
HAL_StatusTypeDef SD_SPI_TransmitReceive(uint8_t *tx, uint8_t *rx, uint16_t len);

#endif
