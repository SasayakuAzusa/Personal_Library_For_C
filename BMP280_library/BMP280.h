/* This is labrary Header for module BMP280 (pressure and temperature sensor) */
/* Author: Trần Lê Nhật Đoan */
/*------------------------------------------*/

#pragma once

/* Includes libraries */
#include <math.h>
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Define Constants */
#define BMP280_I2C_ADDR_PRIMARY     0x76U   //Default BMP280 Address
#define BMP280_I2C_ADDR_SECONDARY   0x77U   //Second BMP280 Address
#define BMP280_CHIP_ID              0x58U
#define BMP280_RESET_CMD            0xB6U

/** @brief Register Definition */
typedef enum {
    BMP280_CALIB_START          = 0x88U,    //Calibration start address
    BMP280_CALIB_END            = 0xA1U,    //Calibration end address
    BMP280_ID                   = 0xD0U,    //Chip ID
    BMP280_RESET                = 0xE0U,    //Reset chip
    BMP280_STATUS               = 0xF3U,    //Show BMP280 status
    BMP280_CTRL_MEAS            = 0xF4U,    //Control Registers
    BMP280_CONFIG               = 0xF5U     //BMP280 Config
} BMP280_RegisterTypeDef;

typedef enum {
    BMP280_PRESS_MSB            = 0xF7U,    //Most significant byte
    BMP280_PRESS_LSB            = 0xF8U,    //Least significant byte
    BMP280_PRESS_XLSB           = 0xF9U     //Extended least significant byte
} BMP280_PressureTypeDef;

typedef enum {
    BMP280_TEMP_MSB             = 0xFAU,    //Most significant byte
    BMP280_TEMP_LSB             = 0xFBU,    //Least significant byte
    BMP280_TEMP_XLSB            = 0xFCU     //Extended least significant byte
} BMP280_TemperatureTypeDef;

/** @brief Operation Mode Definition */
typedef enum {
    BMP280_SLEEP_MODE           = 0x00U,
    BMP280_FORCED_MODE          = 0x01U,
    BMP280_NORMAL_MODE          = 0x03U
} BMP280_ModeTypeDef;

typedef struct {
    uint16_t dig_T1;
    uint16_t dig_P1;
    int16_t  dig_T2;
    int16_t  dig_T3;
    int16_t  dig_P2;
    int16_t  dig_P3;
    int16_t  dig_P4;
    int16_t  dig_P5;
    int16_t  dig_P6;
    int16_t  dig_P7;
    int16_t  dig_P8;
    int16_t  dig_P9;
} BMP280_CalibDataTypeDef;

typedef enum {
    BMP280_OSRS_P_000           = 0x00U,    //Skipped (Output set to 0x80000)
    BMP280_OSRS_P_001           = 0x01U,    //Oversampling x1
    BMP280_OSRS_P_010           = 0x02U,    //Oversampling x2
    BMP280_OSRS_P_011           = 0x03U,    //Oversampling x4
    BMP280_OSRS_P_100           = 0x04U,    //Oversampling x8
    BMP280_OSRS_P_101           = 0x05U,    //Oversampling x16

    BMP280_OSRS_T_000           = 0x00U,    //Skipped (Output set to 0x80000)
    BMP280_OSRS_T_001           = 0x01U,    //Oversampling x1
    BMP280_OSRS_T_010           = 0x02U,    //Oversampling x2
    BMP280_OSRS_T_011           = 0x03U,    //Oversampling x4
    BMP280_OSRS_T_100           = 0x04U,    //Oversampling x8
    BMP280_OSRS_T_101           = 0x05U,    //Oversampling x16
} BMP280_OversamplingTypeDef;

typedef enum {
    BMP280_SPI3W_DISABLE        = 0x00U,    //Disable 3-wire SPI interface when set to 0
    BMP280_SPI3W_ENABLE         = 0x01U,    //Enable 3-wire SPI interface when set to 1
} BMP280_SPI3WTypeDef;

typedef enum {
    BMP280_FILTER_OFF           = 0x00U,    //Turn off filter
    BMP280_FILTER_2             = 0x01U,    //Set filter at 2
    BMP280_FILTER_4             = 0x02U,    //Set filter at 4
    BMP280_FILTER_8             = 0x03U,    //Set filter at 8
    BMP280_FILTER_16            = 0x04U,    //Set filter at 16
} BMP280_FilterTypeDef;

typedef enum {
    BMP280_T_SB_000             = 0x00U,    //Set time stand by 0.5ms
    BMP280_T_SB_001             = 0x01U,    //Set time stand by 62.5ms
    BMP280_T_SB_010             = 0x02U,    //Set time stand by 125ms
    BMP280_T_SB_011             = 0x03U,    //Set time stand by 250ms
    BMP280_T_SB_100             = 0x04U,    //Set time stand by 500ms
    BMP280_T_SB_101             = 0x05U,    //Set time stand by 1000ms
    BMP280_T_SB_110             = 0x06U,    //Set time stand by 2000ms
    BMP280_T_SB_111             = 0x07U,    //Set time stand by 4000ms     
} BMP280_TimeStandByTypeDef;

#ifdef __cplusplus
}
#endif