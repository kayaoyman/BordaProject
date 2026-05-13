#include "stm32f4xx_hal.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "sensors.h"

#define TMP102_ADDR 0x90  // 0x48 << 1
#define BME280_ADD0 0x76
#define SGP30_ADD0 0x58
#define TMP102_REG 0x00

float tmp102sensorRead(I2C_HandleTypeDef *hi2c1){
	float result = 0.0;
	uint8_t tempRead[2]; //index 0 will be the most significant byte, 1 will be the least
	HAL_StatusTypeDef readStatus;
	int16_t combinedResult = 0;

	//the temp register address in the datasheet is given as 000 0000 with a 1 bit shift to the left
	if (hi2c1->State != HAL_I2C_STATE_READY) {
	    HAL_I2C_DeInit(hi2c1);
	    HAL_I2C_Init(hi2c1);
	}
	readStatus = HAL_I2C_Mem_Read(hi2c1, TMP102_ADDR, TMP102_REG, I2C_MEMADD_SIZE_8BIT, tempRead, 2, HAL_MAX_DELAY);
	if (readStatus == HAL_OK){ //I shift MSB to the left by a byte
	   combinedResult = (int16_t)(tempRead[0] << 4) | (tempRead[1] >> 4);
	    if (combinedResult >= 2048){ //larger than 2^11
	    	combinedResult -= 4096; //converting into 2's complement
	    }
	    //data sheet of tmp102 states that only 12 bits of the 16 are used
	    //negative and positive numbers are represented using 2's complement notation
	}
	else if (readStatus == HAL_BUSY){
		printf("the peripheral is busy therefore i2c transfer could not be completed\n");
		return 999.0; //I choose 1000 as the interval of operation for the tmp102 sensor is [-40, 125]C
	}
	else if (readStatus == HAL_TIMEOUT){
		printf("timeout has occurred\n");
		return 1000.0;
	}
	else{ //means readStatus == HAL_ERROR
	    printf("error has occured\n");
	    return 1000.0;
	}
	result = (float)(combinedResult * 0.0625); //0.0625 resolution given in data sheet page 9
	return result;
}

float bme280MimicRead(I2C_HandleTypeDef *hi2c1){
	float result = 30.0 + (rand() % 40); //since regular humidity value is [30, 70] percent
	return result;
}

float sgp30MimicRead(I2C_HandleTypeDef *hi2c1){
	float result = 400.0 + (rand() % 2600); //actual sensor can go up to 60000 ppm but I chose to limit it at 3000
	return result;
}
