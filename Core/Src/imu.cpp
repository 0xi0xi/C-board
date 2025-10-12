//
// Created by zhuxinyue on 2025/10/12.
//
#include "imu.h"
#include "bmi088.h"

IMU::IMU()
{
    for (int i=0 ; i < 3 ; i++)
    {
        acc_xyz[i] = 0.0f;
        gyro_xyz[i] = 0.0f;
    }
}

void IMU::acc_calculate(){
    //读range
    bmi088_accel_read_reg(0x41, &acc_range_raw, 1);
    uint8_t range_sel = acc_range_raw & 0x03;
    float acc_range_g = 3.0f;
    switch (range_sel)
    {
    case 0: acc_range_g = 3.0f;break;
    case 1: acc_range_g = 6.0f;break;
    case 2: acc_range_g = 12.0f;break;
    case 3: acc_range_g = 24.0f;break;
    }
    acc_scale = acc_range_g/32768.0f;

    //读原始数据
    bmi088_accel_read_reg(0x12, rx_acc_buf, 6);
    int16_t raw_x = (int16_t)((rx_acc_buf[1] << 8) | rx_acc_buf[0]);
    int16_t raw_y = (int16_t)((rx_acc_buf[3] << 8) | rx_acc_buf[2]);
    int16_t raw_z = (int16_t)((rx_acc_buf[5] << 8) | rx_acc_buf[4]);

    //换算
    acc_xyz[0] = raw_x * acc_scale;
    acc_xyz[1] = raw_y * acc_scale;
    acc_xyz[2] = raw_z * acc_scale;

    for (int i = 0 ; i < 3 ; i++)
    {
        acc_xyz[i] *= 9.80665f;
    }
}

void IMU::gyro_calculate(){
    //读range
    bmi088_gyro_read_reg(0x0F, &gyro_range_raw, 1);
    uint8_t range_sel = gyro_range_raw & 0x07;
    float gyro_range_dps = 2000.0f;
    switch (range_sel)
    {
    case 0: gyro_range_dps = 2000.0f;break;
    case 1: gyro_range_dps = 1000.0f;break;
    case 2: gyro_range_dps = 500.0f;break;
    case 3: gyro_range_dps = 250.0f;break;
    case 4: gyro_range_dps = 125.0f;break;
    }
    gyro_scale = gyro_range_dps / 32768.0f;

    //读原始
    bmi088_gyro_read_reg(0x02,rx_gyro_buf,6);
    int16_t gyro_raw_x = (int16_t)((rx_gyro_buf[1] << 8 ) | rx_gyro_buf[0]);
    int16_t gyro_raw_y = (int16_t)((rx_gyro_buf[3] << 8 ) | rx_gyro_buf[2]);
    int16_t gyro_raw_z = (int16_t)((rx_gyro_buf[5] << 8 ) | rx_gyro_buf[4]);

    //换算
    gyro_xyz[0] = gyro_raw_x * gyro_scale;
    gyro_xyz[1] = gyro_raw_y * gyro_scale;
    gyro_xyz[2] = gyro_raw_z * gyro_scale;
}