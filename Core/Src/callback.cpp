//
// Created by zhuxinyue on 2025/10/12.
//
#include "main.h"
#include "bmi088.h"

extern TIM_HandleTypeDef htim6;

uint8_t accel_buf[6];
uint8_t gyro_buf[6];

extern "C" void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if(htim->Instance == TIM6)
    {
        bmi088_accel_read_reg(0x15, accel_buf, 6);
        bmi088_gyro_read_reg(0x02, gyro_buf, 6);
    }
}