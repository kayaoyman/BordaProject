#include "medianfilter.h"
#include "circbuffer.h"
#include "blemodule.h"
#include "sensors.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "stm32f4xx_hal.h"
#include "main.h"
#include "cmsis_os.h"

extern osMutexId_t bufferMutex;
extern osSemaphoreId_t semData;
extern filterStruct filterTemp;
extern filterStruct filterHumidity;
extern filterStruct filterCO2;
extern bufferStruct buffer;
extern I2C_HandleTypeDef hi2c1;
extern UART_HandleTypeDef huart2;
extern uint8_t semaphoreCount;

void producer(){
	float tempResult, humidityResult, co2Result;
	uint8_t currentCount;

	while(1){
		osDelay(1000);
		tempResult = tmp102sensorRead(&hi2c1);
		humidityResult = bme280MimicRead(&hi2c1);
		co2Result = sgp30MimicRead(&hi2c1);

		osMutexAcquire(bufferMutex, osWaitForever);
		bufferAdd(&buffer, tempResult, humidityResult, co2Result);
		semaphoreCount++;
		currentCount = semaphoreCount;
		osMutexRelease(bufferMutex);
		osSemaphoreRelease(semData);
		if (currentCount > 1) {
		    char log[100];
		    sprintf(log, "Consumer behind, count: %d\n", currentCount);
		    HAL_UART_Transmit(&huart2, (uint8_t*)log, strlen(log), HAL_MAX_DELAY);

		    uint32_t start = HAL_GetTick();
		    while (currentCount > 1) {
		        if ((HAL_GetTick() - start) > 5000){
		            break; //this is for the case in which the consumer task has halted
		        }
		        osDelay(50);
		        osMutexAcquire(bufferMutex, osWaitForever);
		        currentCount = semaphoreCount;
		        osMutexRelease(bufferMutex);
		    }
		}
	}
}

void consumer(){
	float bufferResults[3], tempResult, humidityResult, co2Result;
	char str[100];
	while(1){
		osSemaphoreAcquire(semData, osWaitForever);
		osMutexAcquire(bufferMutex, osWaitForever);
		bufferRead(&buffer, bufferResults); //i don't need to use the integer return since I cannot read if there is no elements due to semData
		filterAdd(&filterTemp, bufferResults[0]);
		filterAdd(&filterHumidity, bufferResults[1]);
		filterAdd(&filterCO2, bufferResults[2]);
		tempResult = filterResult(&filterTemp);
		humidityResult = filterResult(&filterHumidity);
		co2Result = filterResult(&filterCO2);
		semaphoreCount--;
		osMutexRelease(bufferMutex);
		osSemaphoreRelease(semData);

		sprintf(str, " temperature: %.2f humidity: %.2f co2: %.2f\r\n", tempResult, humidityResult, co2Result);
		bleSendnoDelay(&huart2, str);
		osDelay(1000);
	}
}
