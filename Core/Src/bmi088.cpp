#include "main.h"
#include "spi.h"
#include "bmi088.h"

extern SPI_HandleTypeDef hspi1;
extern uint8_t* rx_data;
extern uint8_t* tx_data;
extern uint8_t length;

void bmi088_init(void) {
    // Soft Reset ACCEL
    BMI088_CS_ACCEL_LOW();
    bmi088_write_reg(0x7E, 0xB6); // Write 0xB6 to ACC_SOFTRESET(0x7E)
    HAL_Delay(1);
    BMI088_CS_ACCEL_HIGH();

    // Soft Reset GYRO
    BMI088_CS_GYRO_LOW();
    bmi088_write_reg(0x14, 0xB6); // Write 0xB6 to GYRO_SOFTRESET(0x14)
    HAL_Delay(30);
    BMI088_CS_GYRO_HIGH();

    // Switch ACCEL to Normal Mode
    BMI088_CS_ACCEL_LOW();
    HAL_Delay(1);
    bmi088_write_reg(0x7D, 0x04); // Write 0x04 to ACC_PWR_CTRL(0x7D)
    HAL_Delay(1);
    BMI088_CS_ACCEL_HIGH();

    // Switch GYRO to Normal Mode
    BMI088_CS_GYRO_LOW();
    HAL_Delay(1);
    bmi088_write_reg(0x11, 0x00);  // GYRO_LPM1 = Normal mode
    HAL_Delay(50);
    BMI088_CS_GYRO_HIGH();
}
// 尝试完成 ↓
void bmi088_write_byte(uint8_t tx_data) {
    HAL_SPI_Transmit(&hspi1, &tx_data, 1, 1000);
    while (HAL_SPI_GetState(&hspi1) == HAL_SPI_STATE_BUSY_TX);
}

void bmi088_read_byte(uint8_t *rx_data, uint8_t length)
{
    HAL_SPI_Receive(&hspi1,rx_data,length,1000);
    while (HAL_SPI_GetState(&hspi1) == HAL_SPI_STATE_BUSY_RX);
}

void bmi088_write_reg(uint8_t reg, uint8_t data)// 向寄存器中写入数据，可参考5.3，5.4寄存器写入方法，先写首位判别符+地址，再写data
{
    uint8_t tx[2];
    tx[0] = reg & 0x7F;
    tx[1] = data;

    BMI088_CS_ACCEL_LOW();
    HAL_SPI_Transmit(&hspi1,tx,2,1000);
    while (HAL_SPI_GetState(&hspi1) == HAL_SPI_STATE_BUSY_TX);
    BMI088_CS_ACCEL_HIGH();
}

// 参考: acc写入，相当于加上片选的 bmi088_write_reg 函数
void bmi088_accel_write_single_reg(uint8_t reg, uint8_t data) {
    BMI088_CS_GYRO_HIGH();
    BMI088_CS_ACCEL_LOW();

    bmi088_write_byte(reg & 0x7F);
    bmi088_write_byte(data);

    BMI088_CS_ACCEL_HIGH();
}

// 尝试完成 ↓
void bmi088_accel_read_reg(uint8_t reg, uint8_t *rx_data, uint8_t length)
{
    uint8_t dummy_byte;
    BMI088_CS_GYRO_HIGH();
    BMI088_CS_ACCEL_LOW();

    bmi088_write_byte(reg | 0x80);
    bmi088_read_byte(&dummy_byte,1);
    bmi088_read_byte(rx_data, length);

    BMI088_CS_ACCEL_HIGH();
}

void bmi088_gyro_write_single_reg(uint8_t reg, uint8_t data)
{
    BMI088_CS_GYRO_HIGH();
    BMI088_CS_ACCEL_LOW();

    bmi088_write_byte(reg & 0x7F);
    bmi088_write_byte(data);

    BMI088_CS_ACCEL_HIGH();
}

void bmi088_gyro_read_reg(uint8_t reg, uint8_t *rx_data, uint8_t length)
{
    BMI088_CS_GYRO_LOW();
    BMI088_CS_ACCEL_HIGH();

    bmi088_write_byte(reg | 0x80);
    bmi088_read_byte(rx_data, length);

    BMI088_CS_GYRO_HIGH();
}