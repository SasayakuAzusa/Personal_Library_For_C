/* This is labrary Source for module BMP280 (pressure and temperature sensor) */
/* Author: Trần Lê Nhật Đoan */
/*------------------------------------------*/

/* Include Libraries */
#include "BMP280.h"
#include <math.h>
#include <stddef.h>

/* Bit positions for CTRL_MEAS (0xF4) */
#define BMP280_CTRL_MEAS_OSRS_T_POS   5U
#define BMP280_CTRL_MEAS_OSRS_P_POS   2U
#define BMP280_CTRL_MEAS_MODE_POS     0U

/* Bit positions for CONFIG (0xF5) */
#define BMP280_CONFIG_T_SB_POS        5U
#define BMP280_CONFIG_FILTER_POS      2U
#define BMP280_CONFIG_SPI3W_EN_POS    0U

/* Raw output value when oversampling is skipped */
#define BMP280_SKIPPED_RAW_VAL        0x80000L

static bool bmp280_handle_is_valid(const BMP280_HandleTypeDef *dev)
{
    if ((dev == NULL) ||
        (dev->i2c_read == NULL) ||
        (dev->i2c_write == NULL) ||
        (dev->delay_ms == NULL)) {
        return false;
    }

    return true;
}

static bool bmp280_config_is_valid(const BMP280_ConfigTypeDef *cfg)
{
    if( cfg == NULL) {
        return false;
    }

    if( (cfg->mode != BMP280_SLEEP_MODE) &&
        (cfg->mode != BMP280_FORCED_MODE) &&
        (cfg->mode != BMP280_NORMAL_MODE)) {
        return false;
    }

    if( (cfg->osrs_t > BMP280_OSRS_T_101) || (cfg->osrs_p > BMP280_OSRS_P_101)) {
        return false;
    }

    if( cfg->filter > BMP280_FILTER_16) {
        return false;
    }

    if( cfg->t_sb > BMP280_T_SB_101) {
        return false;
    }

    return true;
}

/* Initialization BMP280 */
BMP280_StatusTypeDef BMP280_Init(BMP280_HandleTypeDef *dev, const BMP280_ConfigTypeDef *cfg) {
    BMP280_StatusTypeDef status;
    if( !bmp280_handle_is_valid(dev) || !bmp280_config_is_valid(cfg)) {
        return BMP280_ERROR_PARAM;
    }

    dev->initialized = false;
    dev->t_fine = 0;
    uint8_t chip_id = 0U;

    if( dev->i2c_read(dev->dev_addr, (uint8_t)BMP280_ID, &chip_id, 1U) !=0) {
        return BMP280_ERROR_COMM;
    }

    if( chip_id != BMP280_CHIP_ID) {
        return BMP280_ERROR_ID;
    }

    status = BMP280_SoftReset(dev);
    if( status != BMP280_OK) {
        return status;
    }

    status = BMP280_ReadCalibration(dev);
    if( status != BMP280_OK) {
        return status;
    }

    status = BMP280_SetConfig(dev, cfg);
    if( status != BMP280_OK) {
        return status;
    }

    dev->initialized = true;
    return BMP280_OK;
}

/* Soft Reset BMP280 */
BMP280_StatusTypeDef BMP280_SoftReset(BMP280_HandleTypeDef *dev) {
    if( !bmp280_handle_is_valid(dev)) {
        return BMP280_ERROR_PARAM;
    }

    uint8_t cmd = 0xB6U;
    if( dev->i2c_write(dev->dev_addr, (uint8_t)BMP280_RESET, &cmd, 1U) == 0) {
        dev->delay_ms(5U);
        return BMP280_OK;
    }

    else {
        return BMP280_ERROR_COMM;
    }
}

static uint16_t bmp280_parse_u16_le(const uint8_t *p) {
    return (uint16_t)(((uint16_t)p[1] << 8U) | (uint16_t)p[0]);
}

/* Read Calibration */
BMP280_StatusTypeDef BMP280_ReadCalibration(BMP280_HandleTypeDef *dev) {
    uint8_t idx = 0U;
    if( !bmp280_handle_is_valid(dev)) {
        return BMP280_ERROR_PARAM;
    }

    uint8_t buf[24];
    if( dev->i2c_read(dev->dev_addr, (uint8_t)BMP280_CALIB_START, buf, 24U) !=0) {
        return BMP280_ERROR_COMM;
    }

    dev->calib.dig_T1 = bmp280_parse_u16_le(&buf[idx]);idx += 2U;
    dev->calib.dig_T2 = (int16_t)bmp280_parse_u16_le(&buf[idx]);idx += 2U;
    dev->calib.dig_T3 = (int16_t)bmp280_parse_u16_le(&buf[idx]);idx += 2U;
    dev->calib.dig_P1 = bmp280_parse_u16_le(&buf[idx]);idx += 2U;
    dev->calib.dig_P2 = (int16_t)bmp280_parse_u16_le(&buf[idx]);idx += 2U;
    dev->calib.dig_P3 = (int16_t)bmp280_parse_u16_le(&buf[idx]);idx += 2U;
    dev->calib.dig_P4 = (int16_t)bmp280_parse_u16_le(&buf[idx]);idx += 2U;
    dev->calib.dig_P5 = (int16_t)bmp280_parse_u16_le(&buf[idx]);idx += 2U;
    dev->calib.dig_P6 = (int16_t)bmp280_parse_u16_le(&buf[idx]);idx += 2U;
    dev->calib.dig_P7 = (int16_t)bmp280_parse_u16_le(&buf[idx]);idx += 2U;
    dev->calib.dig_P8 = (int16_t)bmp280_parse_u16_le(&buf[idx]);idx += 2U;
    dev->calib.dig_P9 = (int16_t)bmp280_parse_u16_le(&buf[idx]);idx += 2U;

    return BMP280_OK;
}

/* Set Config for BMP280 */
BMP280_StatusTypeDef BMP280_SetConfig(BMP280_HandleTypeDef *dev, const BMP280_ConfigTypeDef *cfg) {
    if( !bmp280_handle_is_valid(dev) || !bmp280_config_is_valid(cfg)) {
        return BMP280_ERROR_PARAM;
    }

    uint8_t config_reg = ((uint8_t)cfg->t_sb << BMP280_CONFIG_T_SB_POS) 
                        | ((uint8_t)cfg->filter << BMP280_CONFIG_FILTER_POS);

    uint8_t ctrl_meas_reg = ((uint8_t)cfg->osrs_t << BMP280_CTRL_MEAS_OSRS_T_POS) 
                        | ((uint8_t)cfg->osrs_p << BMP280_CTRL_MEAS_OSRS_P_POS)
                        | ((uint8_t)cfg->mode << BMP280_CTRL_MEAS_MODE_POS);

    if( dev->i2c_write( dev->dev_addr, (uint8_t)BMP280_CONFIG, &config_reg, 1U) != 0) {
        return BMP280_ERROR_COMM;
    }
    
    if( dev->i2c_write( dev->dev_addr, (uint8_t)BMP280_CTRL_MEAS, &ctrl_meas_reg, 1U) != 0) {
        return BMP280_ERROR_COMM;
    }

    return BMP280_OK;
}

/* Set Mode for BMP280 */
BMP280_StatusTypeDef BMP280_SetMode(BMP280_HandleTypeDef *dev, BMP280_ModeTypeDef mode) {
    if( !bmp280_handle_is_valid(dev)) {
        return BMP280_ERROR_PARAM;
    }

    switch (mode) {
        case BMP280_SLEEP_MODE:
        case BMP280_FORCED_MODE:
        case BMP280_NORMAL_MODE:
            break;
        default:
            return BMP280_ERROR_PARAM;
    }

    uint8_t ctrl_meas_reg = 0U;
    if( dev->i2c_read( dev->dev_addr, (uint8_t)BMP280_CTRL_MEAS, &ctrl_meas_reg, 1U) !=0) {
        return BMP280_ERROR_COMM;
    }

    ctrl_meas_reg &= (uint8_t)(~((uint8_t)0x03U << BMP280_CTRL_MEAS_MODE_POS));
    ctrl_meas_reg |= (uint8_t)((((uint8_t)mode) & 0x03U) << BMP280_CTRL_MEAS_MODE_POS);

    if( dev->i2c_write( dev->dev_addr, (uint8_t)BMP280_CTRL_MEAS, &ctrl_meas_reg, 1U) !=0) {
        return BMP280_ERROR_COMM;
    }
    return BMP280_OK;
}