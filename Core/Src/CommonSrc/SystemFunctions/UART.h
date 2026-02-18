/*
 * UART.h
 *
 *  Created on: Feb 17, 2026
 *      Author: hamza
 */

#include "cmsis_os2.h"


#ifndef UART_H
#define UART_H

#include "main.h"
#include <stdarg.h>

extern osMutexId_t xUARTMutex;

extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart2;

void MX_USART1_UART_Init(void);
void MX_USART2_UART_Init(void);
void UART_InitMutex(void);
void myprintf(const char *fmt, ...);

#endif
