/*
 * circbuffer.h
 *
 *  Created on: 9 Nis 2026
 *      Author: kayao
 */

#ifndef SRC_CIRCBUFFER_H_
#define SRC_CIRCBUFFER_H_

typedef struct{
	float tempArray[10];
	float humidityArray[10];
	float co2Array[10];
	int nextIndex;
	int fullSlots;
} bufferStruct;

void bufferInit(bufferStruct *buf);
void bufferAdd(bufferStruct *buf, float valueTemp, float valueHum, float valueCO2);
int bufferRead(bufferStruct *buf, float *value);

#endif /* SRC_CIRCBUFFER_H_ */
