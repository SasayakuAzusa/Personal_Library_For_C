/* This is library Source for module BMP280 (pressure and temperature sensor) */
/* Author: Trần Lê Nhật Đoan */
/*------------------------------------------*/

/* Include Libraries */
#include "BMP280.h"
#include <stddef.h>

/* Bit positions for CTRL_MEAS (0xF4) */
#define BMP280_CTRL_MEAS_OSRS_T_POS   5U
#define BMP280_CTRL_MEAS_OSRS_P_POS   2U
#define BMP280_CTRL_MEAS_MODE_POS     0U
#define BMP280_CTRL_MEAS_MODE_MASK    0x03U  

/* Bit positions for CONFIG (0xF5) */
#define BMP280_CONFIG_T_SB_POS        5U
#define BMP280_CONFIG_FILTER_POS      2U
#define BMP280_CONFIG_SPI3W_EN_POS    0U

#define BMP280_STATUS_MEASURING_MASK    0x08U   // bit 3: conversion running
#define BMP280_STATUS_IM_UPDATE_MASK    0x01U   // bit 0: NVM copy to registers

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

    if ((dev->dev_addr != BMP280_I2C_ADDR_PRIMARY) &&
        (dev->dev_addr != BMP280_I2C_ADDR_SECONDARY)) {
        return false;
    }

    return true;
}

static BMP280_StatusTypeDef bmp280_wait_ready(
    BMP280_HandleTypeDef *dev,
    uint32_t timeout_ms
) {
    uint8_t status_reg = 0U;

    while (timeout_ms > 0U) {

        if (dev->i2c_read(
                dev->dev_addr,
                (uint8_t)BMP280_STATUS,
                &status_reg,
                1U) != 0) {
            return BMP280_ERROR_COMM;
        }

        if ((status_reg & BMP280_STATUS_MEASURING_MASK) == 0U &&
            (status_reg & BMP280_STATUS_IM_UPDATE_MASK) == 0U) {
            return BMP280_OK;
        }

        dev->delay_ms(1U);
        timeout_ms--;
    }

    return BMP280_ERROR_TIMEOUT;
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

    if( cfg->t_sb > BMP280_T_SB_111) {
        return false;
    }

    if (cfg->spi3w_en > BMP280_SPI3W_ENABLE) {
        return false;
    }

    if (cfg->spi3w_en > BMP280_SPI3W_ENABLE) {
        return false;
    }

    return true;
}

/* Wait until BMP280 finishes the current measurement */
static BMP280_StatusTypeDef bmp280_wait_status_clear(BMP280_HandleTypeDef *dev,
                                                     uint8_t mask, uint32_t timeout_ms)
{
    uint8_t st = 0U;
    for (uint32_t i = 0U; i < timeout_ms; i++) {
        if (dev->i2c_read(dev->dev_addr, (uint8_t)BMP280_STATUS, &st, 1U) != 0) {
            return BMP280_ERROR_COMM;
        }
        if ((st & mask) == 0U) {
            return BMP280_OK;
        }
        dev->delay_ms(1U);
    }
    return BMP280_ERROR_TIMEOUT;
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

<<<<<<< HEAD
    uint8_t cmd = (uint8_t)BMP280_RESET_CMD;
    if( dev->i2c_write(dev->dev_addr, (uint8_t)BMP280_RESET, &cmd, 1U) != 0) {
=======
    uint8_t cmd = 0xB6U;
    if( dev->i2c_write(dev->dev_addr, (uint8_t)BMP280_RESET, &cmd, 1U) == 0) {
        dev->delay_ms(5U);
        return BMP280_OK;
    }

    else {
>>>>>>> 9134bb3e9819ef44e6160cbdc63100f93bdc282f
        return BMP280_ERROR_COMM;
    }

    dev->delay_ms(2U);
    return bmp280_wait_status_clear(dev, BMP280_STATUS_IM_UPDATE_MASK, 20U);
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
                        | ((uint8_t)cfg->filter << BMP280_CONFIG_FILTER_POS)
                        | ((uint8_t)cfg->spi3w_en << BMP280_CONFIG_SPI3W_EN_POS);

    uint8_t ctrl_meas_reg = ((uint8_t)cfg->osrs_t << BMP280_CTRL_MEAS_OSRS_T_POS) 
                        | ((uint8_t)cfg->osrs_p << BMP280_CTRL_MEAS_OSRS_P_POS)
                        | ((uint8_t)cfg->mode << BMP280_CTRL_MEAS_MODE_POS);

    uint8_t sleep_reg = (uint8_t)(((uint8_t)cfg->osrs_t << BMP280_CTRL_MEAS_OSRS_T_POS)
                        | ((uint8_t)cfg->osrs_p << BMP280_CTRL_MEAS_OSRS_P_POS)
                        | ((uint8_t)BMP280_SLEEP_MODE << BMP280_CTRL_MEAS_MODE_POS));

    if( dev->i2c_write( dev->dev_addr, (uint8_t)BMP280_CTRL_MEAS, &sleep_reg, 1U) != 0) {
        return BMP280_ERROR_COMM;
    }

    if( dev->i2c_write( dev->dev_addr, (uint8_t)BMP280_CONFIG, &config_reg, 1U) != 0) {
        return BMP280_ERROR_COMM;
    }
    
    if( dev->i2c_write( dev->dev_addr, (uint8_t)BMP280_CTRL_MEAS, &ctrl_meas_reg, 1U) != 0) {
        return BMP280_ERROR_COMM;
    }

    dev->config = *cfg;
    return BMP280_OK;
}

/* Set Mode for BMP280 */
BMP280_StatusTypeDef BMP280_SetMode(BMP280_HandleTypeDef *dev, BMP280_ModeTypeDef mode)
{
    if (!bmp280_handle_is_valid(dev)) {
        return BMP280_ERROR_PARAM;
    }

    if (!dev->initialized) {
        return BMP280_ERROR_NOT_INIT;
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

    if (dev->i2c_read(dev->dev_addr, (uint8_t)BMP280_CTRL_MEAS,
                      &ctrl_meas_reg, 1U) != 0) {
        return BMP280_ERROR_COMM;
    }

    /* Clear the mode bits before setting the new mode */
    ctrl_meas_reg &= (uint8_t)(~BMP280_CTRL_MEAS_MODE_MASK);
    ctrl_meas_reg |= (uint8_t)mode;

    if (dev->i2c_write(dev->dev_addr, (uint8_t)BMP280_CTRL_MEAS,
                       &ctrl_meas_reg, 1U) != 0) {
        return BMP280_ERROR_COMM;
    }

    /* Update the software configuration only after a successful write */
    dev->config.mode = mode;

    return BMP280_OK;
}

/* Read raw status from environment */
BMP280_StatusTypeDef BMP280_ReadRaw(BMP280_HandleTypeDef *dev, int32_t *raw_p, int32_t *raw_t) {
    if( !bmp280_handle_is_valid(dev) || raw_t == NULL || raw_p == NULL) {
        return BMP280_ERROR_PARAM;
    }

    if (!dev->initialized) {
        return BMP280_ERROR_NOT_INIT;
    }

    uint8_t buf[6] = {0};
    if( dev->i2c_read( dev->dev_addr, (uint8_t)BMP280_PRESS_MSB, buf, 6U) !=0) {
        return BMP280_ERROR_COMM;
    }

    uint32_t adc_p = (((uint32_t) buf[0] << 12U) |
                      ((uint32_t) buf[1] << 4U)  |
                      ((uint32_t) buf[2] >> 4U));

    uint32_t adc_t = (((uint32_t) buf[3] << 12U) |
                      ((uint32_t) buf[4] << 4U)  |
                      ((uint32_t) buf[5] >> 4U));
    
    *raw_p = (int32_t)adc_p;
    *raw_t = (int32_t)adc_t;
    return BMP280_OK;
}
/* Caculate temperature into float */
static double bmp280_compensate_T_double(const BMP280_CalibDataTypeDef *calib,
                                          int32_t adc_t,
                                          int32_t *t_fine_out) {
    double var1 = (((double)adc_t / 16384.0) - ((double)calib->dig_T1 / 1024.0)) *
                  (double)calib->dig_T2;
    double var2 = ((((double)adc_t / 131072.0) - ((double)calib->dig_T1 / 8192.0)) *
                   (((double)adc_t / 131072.0) - ((double)calib->dig_T1 / 8192.0))) *
                  (double)calib->dig_T3;
    int32_t t_fine = (int32_t)(var1 + var2);

    if (t_fine_out != NULL) {
        *t_fine_out = t_fine;
    }

    return (var1 + var2) / 5120.0;
}

/* Caculate pressure into float */
static double bmp280_compensate_P_double(const BMP280_CalibDataTypeDef *calib,
                                          int32_t adc_p,
                                          int32_t t_fine) {
    double var1 = ((double)t_fine / 2.0) - 64000.0;
    double var2 = var1 * var1 * ((double)calib->dig_P6) / 32768.0;
    var2 = var2 + (var1 * ((double)calib->dig_P5) * 2.0);
    var2 = (var2 / 4.0) + (((double)calib->dig_P4) * 65536.0);
    var1 = (((double)calib->dig_P3) * var1 * var1 / 524288.0 +
            ((double)calib->dig_P2) * var1) / 524288.0;
    var1 = (1.0 + (var1 / 32768.0)) * (double)calib->dig_P1;

    if (var1 == 0.0) {
        return 0.0;
    }

    double p = 1048576.0 - (double)adc_p;
    p = (p - (var2 / 4096.0)) * 6250.0 / var1;
    var1 = ((double)calib->dig_P9) * p * p / 2147483648.0;
    var2 = p * ((double)calib->dig_P8) / 32768.0;
    p = p + ((var1 + var2 + (double)calib->dig_P7) / 16.0);

    return p;
}

<<<<<<< HEAD


static BMP280_StatusTypeDef bmp280_forced_measure(BMP280_HandleTypeDef *dev)
{
    uint8_t reg = (uint8_t)(((uint8_t)dev->config.osrs_t << BMP280_CTRL_MEAS_OSRS_T_POS) |
                            ((uint8_t)dev->config.osrs_p << BMP280_CTRL_MEAS_OSRS_P_POS) |
                            ((uint8_t)BMP280_FORCED_MODE << BMP280_CTRL_MEAS_MODE_POS));

    if (dev->i2c_write(dev->dev_addr, (uint8_t)BMP280_CTRL_MEAS, &reg, 1U) != 0) {
        return BMP280_ERROR_COMM;
    }

    dev->delay_ms(1U);                       /* để cờ measuring kịp lên */
    return bmp280_wait_status_clear(dev, BMP280_STATUS_MEASURING_MASK, 100U);
=======
/* Wait until BMP280 finishes the current measurement */
static BMP280_StatusTypeDef bmp280_wait_measurement_done(
    BMP280_HandleTypeDef *dev)
{
    uint8_t sensor_status = 0U;

    for (uint32_t timeout = 0U; timeout < 100U; timeout++) {

        if (dev->i2c_read(dev->dev_addr, (uint8_t)BMP280_STATUS,
                          &sensor_status, 1U) != 0) {
            return BMP280_ERROR_COMM;
        }

        /* Bit 3 = measuring: 0 means measurement is complete */
        if ((sensor_status & BMP280_STATUS_MEASURING_MASK) == 0U) {
            return BMP280_OK;
        }

        dev->delay_ms(1U);
    }

    return BMP280_ERROR_TIMEOUT;
>>>>>>> 9134bb3e9819ef44e6160cbdc63100f93bdc282f
}

/* Read compensated temperature and pressure */
BMP280_StatusTypeDef BMP280_ReadData(BMP280_HandleTypeDef *dev,
                                     float *temperature_c,
                                     float *pressure_pa)
{
    if (!bmp280_handle_is_valid(dev) ||
        (temperature_c == NULL) ||
        (pressure_pa == NULL)) {
        return BMP280_ERROR_PARAM;
    }

    /* Check initialization before accessing configuration */
    if (!dev->initialized) {
        return BMP280_ERROR_NOT_INIT;
    }

    /* Check whether temperature or pressure oversampling is skipped */
    if ((dev->config.osrs_t == BMP280_OSRS_T_000) ||
        (dev->config.osrs_p == BMP280_OSRS_P_000)) {
        return BMP280_ERROR_PARAM;
    }

    /*
     * In Forced Mode, wait for the conversion to finish
     * before reading the output registers.
     */
    if (dev->config.mode == BMP280_FORCED_MODE) {
<<<<<<< HEAD
        BMP280_StatusTypeDef st = bmp280_forced_measure(dev);
        if (st != BMP280_OK) {
            return st;
=======
        BMP280_StatusTypeDef status =
            bmp280_wait_measurement_done(dev);

        if (status != BMP280_OK) {
            return status;
>>>>>>> 9134bb3e9819ef44e6160cbdc63100f93bdc282f
        }
    }

    int32_t raw_pressure = 0;
    int32_t raw_temperature = 0;

    BMP280_StatusTypeDef status =
        BMP280_ReadRaw(dev, &raw_pressure, &raw_temperature);

    if (status != BMP280_OK) {
        return status;
    }

    if ((raw_pressure == BMP280_SKIPPED_RAW_VAL) ||
        (raw_temperature == BMP280_SKIPPED_RAW_VAL)) {
        return BMP280_ERROR;
    }

    int32_t t_fine = 0;

    double temp_c = bmp280_compensate_T_double(
        &dev->calib, raw_temperature, &t_fine);

    double press_pa = bmp280_compensate_P_double(
        &dev->calib, raw_pressure, t_fine);
<<<<<<< HEAD

    if (press_pa <= 0.0) {
        return BMP280_ERROR;
    }
=======
>>>>>>> 9134bb3e9819ef44e6160cbdc63100f93bdc282f

    *temperature_c = (float)temp_c;
    *pressure_pa = (float)press_pa;

    dev->t_fine = t_fine;

    return BMP280_OK;
}
