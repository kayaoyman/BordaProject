#include "stm32f4xx_hal.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "medianfilter.h"


void filterInit(filterStruct *filt){
	for (int i = 0; i < 5; i++){filt -> array[i] = 0;}
	filt -> fullSlots = 0;
	filt -> nextIndex = 0;
}

void filterSort(float tempArray[], int size){
	for (int i = 0; i < size - 1; i++) {
		for (int j = 0; j < size - i - 1; j++) {
			if (tempArray[j] > tempArray[j + 1]) {
				float temp = tempArray[j];
				tempArray[j] = tempArray[j + 1];
				tempArray[j + 1] = temp;
			}
		}
	}
}

void filterAdd(filterStruct *filt, float value){
	if (filt->fullSlots == 5){
		filt -> array[filt->nextIndex] = value;
		if(filt->nextIndex == 4){filt->nextIndex = 0;}
		else {filt->nextIndex++;}
	}
	else {
		filt -> array[filt->nextIndex] = value;
		if(filt->nextIndex == 4){filt->nextIndex = 0;} //if we have 4 elements, adding the 5th
		else{filt->nextIndex++;}
		filt->fullSlots++;
	}
}

float filterResult(filterStruct *filt){
	int numElements = filt -> fullSlots;
    float tempArray[numElements];
    memcpy(tempArray, filt -> array, numElements * sizeof(float));
    filterSort(tempArray, numElements);
    return tempArray[(numElements - 1) / 2];
}
