//
// Created by zhuxinyue on 2025/10/12.
//

#ifndef BMI088_IMU_H
#define BMI088_IMU_H

#include <stdint.h>

class IMU
{
private:
    uint8_t acc_range_raw;
    uint8_t gyro_range_raw;

    float acc_scale;
    float gyro_scale;

    uint8_t rx_acc_buf[6];
    uint8_t rx_gyro_buf[6];

public:
    IMU();
    void acc_calculate();
    void gyro_calculate();

    float acc_xyz[3];
    float gyro_xyz[3];
};

#endif //BMI088_IMU_H