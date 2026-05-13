#include "stm32f4xx_hal.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "circbuffer.h"

void bufferInit(bufferStruct *buf){
	for (int i = 0; i < 10; i++){
		buf -> tempArray[i] = 0;
		buf -> humidityArray[i] = 0;
		buf -> co2Array[i] = 0;
	}
	buf -> fullSlots = 0;
	buf -> nextIndex = 0;
}

void bufferAdd(bufferStruct *buf, float valueTemp, float valueHum, float valueCO2){
	if (buf->fullSlots == 10){
		buf -> tempArray[buf->nextIndex] = valueTemp;
		buf -> humidityArray[buf->nextIndex] = valueHum;
		buf -> co2Array[buf->nextIndex] = valueCO2;
		if(buf->nextIndex == 9){buf->nextIndex = 0;}
		else {buf->nextIndex++;}
	}
	else {
		buf -> tempArray[buf->nextIndex] = valueTemp;
		buf -> humidityArray[buf->nextIndex] = valueHum;
		buf -> co2Array[buf->nextIndex] = valueCO2;
		if(buf->nextIndex == 9){buf->nextIndex = 0;} //if we have 9 elements, adding the 10th
		else{buf->nextIndex++;}
		buf->fullSlots++;
	}
}

int bufferRead(bufferStruct *buf, float *value){
	int index;
	if (buf->fullSlots == 10){
		index = buf -> nextIndex;
		value[0] = buf -> tempArray[index];
		value[1] = buf -> humidityArray[index];
		value[2] = buf -> co2Array[index];
		return 0;
	}
	else if (buf->fullSlots > 0 && buf->fullSlots < 10){
		value[0] = buf -> tempArray[0];
		value[1] = buf -> humidityArray[0];
		value[2] = buf -> co2Array[0];
		return 0;
	}
	else {
		return -1;
	}
}
