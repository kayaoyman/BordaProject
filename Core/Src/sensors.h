/*
 * sensors.h
 *
 *  Created on: 8 Nis 2026
 *      Author: kayao
 */

#ifndef SRC_SENSORS_H_
#define SRC_SENSORS_H_

float tmp102sensorRead(I2C_HandleTypeDef *hi2c1);
float bme280MimicRead(I2C_HandleTypeDef *hi2c1);
float sgp30MimicRead(I2C_HandleTypeDef *hi2c1);

#endif /* SRC_SENSORS_H_ */
