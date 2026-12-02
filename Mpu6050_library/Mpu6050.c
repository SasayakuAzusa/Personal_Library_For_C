/* This is library Header for module DS3231 (real time module) */
/* Author: Trần Lê Nhật Đoan */
/*------------------------------------------*/

/* Include Libraries */
#include "mpu6050.h"
#include <wiringPi.h>
#include <wiringPiI2C.h>
#include <math.h>

/* Constants */
#define RAD_TO_DEG  57.29577951f

/* Internal Inline Helper */
/**
 * @brief  Parses raw 14-byte I2C buffer directly into the handle's nested sensorData struct.
 */
static inline void MPU_ParseDataBuffer(MPU6050_HandleTypeDef *hmpu, uint8_t *buffer) {
    int16_t rawAccelX = (int16_t)((buffer[0U]  << 8U) | buffer[1U]);
    int16_t rawAccelY = (int16_t)((buffer[2U]  << 8U) | buffer[3U]);
    int16_t rawAccelZ = (int16_t)((buffer[4U]  << 8U) | buffer[5U]);
    
    int16_t rawTemp   = (int16_t)((buffer[6U]  << 8U) | buffer[7U]);
    
    int16_t rawGyroX  = (int16_t)((buffer[8U]  << 8U) | buffer[9U]);
    int16_t rawGyroY  = (int16_t)((buffer[10U] << 8U) | buffer[11U]);
    int16_t rawGyroZ  = (int16_t)((buffer[12U] << 8U) | buffer[13U]);

    hmpu->sensorData.accelX = (float)rawAccelX / hmpu->accelScaler;
    hmpu->sensorData.accelY = (float)rawAccelY / hmpu->accelScaler;
    hmpu->sensorData.accelZ = (float)rawAccelZ / hmpu->accelScaler;

    hmpu->sensorData.gyroX  = (float)rawGyroX / hmpu->gyroScaler;
    hmpu->sensorData.gyroY  = (float)rawGyroY / hmpu->gyroScaler;
    hmpu->sensorData.gyroZ  = (float)rawGyroZ / hmpu->gyroScaler;

    hmpu->sensorData.temp   = ((float)rawTemp / 340.0f) + 36.53f;
}

/* Configuration API (Setters) */
void MPU6050_SetSleepMode(MPU6050_HandleTypeDef *hmpu, MPU6050_SleepModeTypeDef sleepMode) {
    uint8_t pwr1 = (uint8_t)wiringPiI2CReadReg8(hmpu->i2cFd, (int)MPU6050_REG_PWR_MGMT_1);
    pwr1 &= ~(0x40U); /* Clear sleep bit */
    pwr1 |= (uint8_t)sleepMode;
    wiringPiI2CWriteReg8(hmpu->i2cFd, (int)MPU6050_REG_PWR_MGMT_1, (int)pwr1);
}

void MPU6050_SetClockSource(MPU6050_HandleTypeDef *hmpu, MPU6050_ClockSourceTypeDef clockSrc) {
    hmpu->clockSource = clockSrc; /*!< Synchronize struct status */
    uint8_t pwr1 = (uint8_t)wiringPiI2CReadReg8(hmpu->i2cFd, (int)MPU6050_REG_PWR_MGMT_1);
    pwr1 &= 0xF8U; /* Clear bits 2:0 */
    pwr1 |= (uint8_t)clockSrc;
    wiringPiI2CWriteReg8(hmpu->i2cFd, (int)MPU6050_REG_PWR_MGMT_1, (int)pwr1);
}

void MPU6050_SetAccelRange(MPU6050_HandleTypeDef *hmpu, MPU6050_AccelRangeTypeDef range) {
    hmpu->accelRange = range; /*!< Synchronize struct status */
    wiringPiI2CWriteReg8(hmpu->i2cFd, (int)MPU6050_REG_ACCEL_CONFIG, (int)range);
    
    switch (range) {
        case MPU6050_ACCEL_RANGE_2G:  hmpu->accelScaler = 16384.0f; break;
        case MPU6050_ACCEL_RANGE_4G:  hmpu->accelScaler = 8192.0f;  break;
        case MPU6050_ACCEL_RANGE_8G:  hmpu->accelScaler = 4096.0f;  break;
        case MPU6050_ACCEL_RANGE_16G: hmpu->accelScaler = 2048.0f;  break;
    }
}

void MPU6050_SetGyroRange(MPU6050_HandleTypeDef *hmpu, MPU6050_GyroRangeTypeDef range) {
    hmpu->gyroRange = range; /*!< Synchronize struct status */
    wiringPiI2CWriteReg8(hmpu->i2cFd, (int)MPU6050_REG_GYRO_CONFIG, (int)range);
    
    switch (range) {
        case MPU6050_GYRO_RANGE_250:  hmpu->gyroScaler = 131.0f;  break;
        case MPU6050_GYRO_RANGE_500:  hmpu->gyroScaler = 65.5f;   break;
        case MPU6050_GYRO_RANGE_1000: hmpu->gyroScaler = 32.8f;   break;
        case MPU6050_GYRO_RANGE_2000: hmpu->gyroScaler = 16.4f;   break;
    }
}

void MPU6050_SetDLPF(MPU6050_HandleTypeDef *hmpu, MPU6050_DLPFTypeDef dlpf) {
    hmpu->dlpfConfig = dlpf; /*!< Synchronize struct status */
    wiringPiI2CWriteReg8(hmpu->i2cFd, (int)MPU6050_REG_CONFIG, (int)dlpf);
}

void MPU6050_SetSampleRate(MPU6050_HandleTypeDef *hmpu, uint8_t rateDiv) {
    hmpu->sampleRateDiv = rateDiv; /*!< Synchronize struct status */
    wiringPiI2CWriteReg8(hmpu->i2cFd, (int)MPU6050_REG_SMPLRT_DIV, (int)rateDiv);
}

/* Initialization API */
int MPU6050_Init(MPU6050_HandleTypeDef *hmpu) {
    hmpu->i2cFd = wiringPiI2CSetup((int)hmpu->deviceAddress);
    if (hmpu->i2cFd < 0) {
        return -1;  
    }

    uint8_t whoAmI = (uint8_t)wiringPiI2CReadReg8(hmpu->i2cFd, (int)MPU6050_REG_WHO_AM_I);
    if (hmpu->deviceAddress == MPU6050_DEFAULT_ADDRESS) {
        if (whoAmI != MPU6050_DEFAULT_WHO_AM_I_ID) { return -2; }
    } else {
        if (whoAmI != MPU6050_ALTERNATE_WHO_AM_I_ID) { return -2; }
    }

    /* Wake MPU up and apply Clock Source */
    MPU6050_SetSleepMode(hmpu, MPU6050_SLEEP_DISABLE);
    delay(100U);    
    MPU6050_SetClockSource(hmpu, hmpu->clockSource);

    /* Apply User Settings via Setters */
    MPU6050_SetAccelRange(hmpu, hmpu->accelRange);
    MPU6050_SetGyroRange(hmpu, hmpu->gyroRange);
    MPU6050_SetDLPF(hmpu, hmpu->dlpfConfig);
    MPU6050_SetSampleRate(hmpu, hmpu->sampleRateDiv);

    hmpu->roll  = 0.0f;
    hmpu->pitch = 0.0f;
    hmpu->yaw   = 0.0f;

    return 0; 
}

/* Polling Data Reading API */
void MPU6050_ReadAll(MPU6050_HandleTypeDef *hmpu) {
    uint8_t buffer[14U];
    for (uint8_t i = 0U; i < 14U; i++) {
        buffer[i] = (uint8_t)wiringPiI2CReadReg8(hmpu->i2cFd, (int)((uint8_t)MPU6050_REG_ACCEL_XOUT_H + i));
    }
    MPU_ParseDataBuffer(hmpu, buffer);
}