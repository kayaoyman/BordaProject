/*
 * blemodule.h
 *
 *  Created on: 10 Nis 2026
 *      Author: kayao
 */
#include <stdint.h>
#include "stm32f4xx_hal.h"
#include "circbuffer.h"
#ifndef SRC_BLEMODULE_H_
#define SRC_BLEMODULE_H_

void bleSend(UART_HandleTypeDef *huart, const char *str);
void bleWait(uint32_t ms);
int bleWaitConnection(uint32_t ms);
void bleAdvertise(UART_HandleTypeDef *huart);
void statCalc(bufferStruct *buf, float *ans);
void bleSetup(UART_HandleTypeDef *huart);
void bleSendnoDelay(UART_HandleTypeDef *huart, const char *str);

#endif /* SRC_BLEMODULE_H_ */
