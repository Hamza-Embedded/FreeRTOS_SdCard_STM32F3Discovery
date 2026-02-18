/*
 * I2C.h
 *
 *  Created on: Feb 17, 2026
 *      Author: hamza
 */

//#ifndef SRC_COMMONSRC_COMMUNICATION_I2C_H_
//#define SRC_COMMONSRC_COMMUNICATION_I2C_H_
//
//
//
//#endif /* SRC_COMMONSRC_COMMUNICATION_I2C_H_ */

#ifndef I2C_MODULE_H
#define I2C_MODULE_H

#include "stm32f3xx_hal.h"

extern I2C_HandleTypeDef hi2c1;

void I2C1_Init(void);

#endif
