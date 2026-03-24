/*
 * mpu6050.h
 *
 *  Created on: Sep 9, 2025
 *      Author: dehty
 */

#ifndef INC_MPU6050_H_
#define INC_MPU6050_H_

#include "main.h"

// Адреса пристрою та регістри
#define MPU6050_ADDR 0xD0
#define WHO_AM_I_REG 0x75
#define PWR_MGMT_1_REG 0x6B
#define SMPLRT_DIV_REG 0x19
#define GYRO_CONFIG_REG 0x1B
#define ACCEL_CONFIG_REG 0x1C
#define ACCEL_XOUT_H_REG 0x3B
#define GYRO_XOUT_H_REG 0x43

// Структура для зберігання даних
typedef struct {
    float Ax, Ay, Az;
    float Gx, Gy, Gz;
} MPU6050_Data;

// Оголошення функцій
void MPU6050_Init(I2C_HandleTypeDef *hi2c);
void MPU6050_Read_All(I2C_HandleTypeDef *hi2c, MPU6050_Data *data);

#endif /* INC_MPU6050_H_ */
