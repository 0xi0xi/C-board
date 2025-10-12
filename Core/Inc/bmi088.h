//
// Created by zhuxinyue on 2025/10/12.
//

#ifndef BMI088_BMI088_H
#define BMI088_BMI088_H
#ifdef __cplusplus
extern"C"{
#endif


#include "main.h"
#define BMI088_CS_ACCEL_LOW()   HAL_GPIO_WritePin(CS1_Accel_GPIO_Port, CS1_Accel_Pin, GPIO_PIN_RESET)
#define BMI088_CS_ACCEL_HIGH()  HAL_GPIO_WritePin(CS1_Accel_GPIO_Port, CS1_Accel_Pin, GPIO_PIN_SET)
#define BMI088_CS_GYRO_LOW()  HAL_GPIO_WritePin(CS1_Gyro_GPIO_Port, CS1_Gyro_Pin, GPIO_PIN_RESET)
#define BMI088_CS_GYRO_HIGH()  HAL_GPIO_WritePin(CS1_Gyro_GPIO_Port, CS1_Gyro_Pin, GPIO_PIN_SET)
void bmi088_init(void);
void bmi088_write_byte(uint8_t tx_data) ;
void bmi088_read_byte(uint8_t *rx_data, uint8_t length);
void bmi088_write_reg(uint8_t reg, uint8_t data);
void bmi088_accel_write_single_reg(uint8_t reg, uint8_t data);
void bmi088_accel_read_reg(uint8_t reg, uint8_t *rx_data, uint8_t length);
void bmi088_gyro_read_reg(uint8_t reg, uint8_t *rx_data, uint8_t length);
void bmi088_gyro_write_single_reg(uint8_t reg, uint8_t tx_data);

#ifdef __cplusplus
    }
#endif
#endif //BMI088_BMI088_H
