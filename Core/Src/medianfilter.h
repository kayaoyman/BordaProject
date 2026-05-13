/*
 * medianfilter.h
 *
 *  Created on: 8 Nis 2026
 *      Author: kayao
 */

#ifndef SRC_MEDIANFILTER_H_
#define SRC_MEDIANFILTER_H_

typedef struct{
	float array[5]; //I choose 5 to be the array length
	int nextIndex;
	int fullSlots;
} filterStruct;

void filterInit(filterStruct *filt);
void filterSort(float tempArray[], int size);
float filterResult(filterStruct *filt);
void filterAdd(filterStruct *filt, float value);

#endif /* SRC_MEDIANFILTER_H_ */
