//
// Created by zhuxinyue on 2025/10/12.
//
#include "main.h"
#include "imu.h"

extern TIM_HandleTypeDef htim6;

uint8_t accel_buf[6];
uint8_t gyro_buf[6];
IMU imu;

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if(htim->Instance == TIM6)
    {
        imu.acc_calculate();
        imu.gyro_calculate();
    }
}