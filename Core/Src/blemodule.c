#include "blemodule.h"
#include "stm32f4xx_hal.h"
#include "circbuffer.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <main.h>

void bleSend(UART_HandleTypeDef *huart, const char *str){
	HAL_UART_Transmit(huart, (uint8_t*)str, strlen(str), HAL_MAX_DELAY);
	HAL_Delay(100);
}

void bleWait(uint32_t ms){
	HAL_Delay(ms); //this is blocking
}

int bleWaitConnection(uint32_t ms){
    uint32_t start = HAL_GetTick();
    while (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_1) != GPIO_PIN_SET) {
        if ((HAL_GetTick() - start) >= ms) {
            return 0; //connection failed
        }
        HAL_Delay(50);
    }
    return 1; //connection successful
}

void bleAdvertise(UART_HandleTypeDef *huart){
	while(1){
		bleSend(huart, "LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL");
		//data sheet states that any string that has more than 80 characters wakes up the module, therefore I send 81
		if(bleWaitConnection(7000)){
			return;
		}
		bleSend(huart, "AT+SLEEP");
		bleWait(23000); //waiting for the remaining 23 seconds
	}
}

void bleSendnoDelay(UART_HandleTypeDef *huart, const char *str){
	HAL_UART_Transmit(huart, (uint8_t*)str, strlen(str), HAL_MAX_DELAY);
}

void bleSetup(UART_HandleTypeDef *huart){
	bleSend(huart, "AT");
	bleSend(huart, "AT+CLEAR");
	bleSend(huart, "AT+RESET");
	bleWait(500); //wait after reset
	bleSend(huart, "AT+NAMEKAYA");
	bleSend(huart, "AT+BAUD0");
	bleSend(huart, "AT+ROLE0");
	bleSend(huart, "AT+ADTY0");
	bleSend(huart, "AT+ADVIF"); //i could do a max advertisement of 7 seconds. 30 seconds are not possible by the hm10
	bleSend(huart, "AT+SLEEP");
}

void statCalc(bufferStruct *buf, float *ans){
	int arrayLen = 3, i;
	float min, max, median, tempArray[3], mean = 0, stdDev = 0;
	bufferRead(buf, tempArray);
	for (i = 1; i < arrayLen; i++){ //i use insertion sort here (another alternative to the bubble sort I used in the median filter)
	    float value = tempArray[i];
	    int j = i - 1;
	    while (j >= 0 && tempArray[j] > value){
	        tempArray[j + 1] = tempArray[j];
	        j--;
	    }
	    tempArray[j + 1] = value;
	}
	min = tempArray[0];
	max = tempArray[(arrayLen - 1)];
	median = tempArray[arrayLen / 2];

	for(i = 0; i < arrayLen; i++){
		mean += tempArray[i];
	}
	mean /= arrayLen;
	for(i = 0; i < arrayLen; i++){
		stdDev += powf((tempArray[i] - mean), 2);
	}
	if((arrayLen - 1) > 0){
		stdDev =  sqrtf(stdDev / (arrayLen - 1));
	}
	ans[0] = stdDev;
	ans[1] = max;
	ans[2] = min;
	ans[3] = median;
}
