#include "mpu6050.h"
#include <string.h>

extern I2C_HandleTypeDef hi2c1; // Це потрібно, щоб отримати доступ до hi2c1 з main.c

void MPU6050_Init(I2C_HandleTypeDef *hi2c) {
    uint8_t check;
    uint8_t Data;

    // Перевірка ID пристрою
    HAL_I2C_Mem_Read(hi2c, MPU6050_ADDR, WHO_AM_I_REG, 1, &check, 1, 1000);
    if (check != 0x68) {
        // Обробка помилки, якщо ID не збігається
        // Можна додати Error_Handler();
    }

    // Увімкнення датчика
    Data = 0;
    HAL_I2C_Mem_Write(hi2c, MPU6050_ADDR, PWR_MGMT_1_REG, 1, &Data, 1, 1000);

    // Встановлення швидкості
    Data = 0x07;
    HAL_I2C_Mem_Write(hi2c, MPU6050_ADDR, SMPLRT_DIV_REG, 1, &Data, 1, 1000);

    // Налаштування гіроскопа (±250°/s)
    Data = 0x00;
    HAL_I2C_Mem_Write(hi2c, MPU6050_ADDR, GYRO_CONFIG_REG, 1, &Data, 1, 1000);

    // Налаштування акселерометра (±2g)
    Data = 0x00;
    HAL_I2C_Mem_Write(hi2c, MPU6050_ADDR, ACCEL_CONFIG_REG, 1, &Data, 1, 1000);
}

void MPU6050_Read_All(I2C_HandleTypeDef *hi2c, MPU6050_Data *data) {
    uint8_t Rec_Data[14];

    // Читання 14 байтів даних з гіроскопа та акселерометра
    HAL_I2C_Mem_Read(hi2c, MPU6050_ADDR, ACCEL_XOUT_H_REG, 1, Rec_Data, 14, 1000);

    // Перетворення необроблених даних акселерометра
    int16_t Accel_X_RAW = (int16_t)(Rec_Data[0] << 8 | Rec_Data[1]);
    int16_t Accel_Y_RAW = (int16_t)(Rec_Data[2] << 8 | Rec_Data[3]);
    int16_t Accel_Z_RAW = (int16_t)(Rec_Data[4] << 8 | Rec_Data[5]);

    // Перетворення необроблених даних гіроскопа
    int16_t Gyro_X_RAW = (int16_t)(Rec_Data[8] << 8 | Rec_Data[9]);
    int16_t Gyro_Y_RAW = (int16_t)(Rec_Data[10] << 8 | Rec_Data[11]);
    int16_t Gyro_Z_RAW = (int16_t)(Rec_Data[12] << 8 | Rec_Data[13]);

    // Конвертація в 'g' та °/s
    data->Ax = (float)Accel_X_RAW / 16384.0;
    data->Ay = (float)Accel_Y_RAW / 16384.0;
    data->Az = (float)Accel_Z_RAW / 16384.0;
    data->Gx = (float)Gyro_X_RAW / 131.0;
    data->Gy = (float)Gyro_Y_RAW / 131.0;
    data->Gz = (float)Gyro_Z_RAW / 131.0;
}
