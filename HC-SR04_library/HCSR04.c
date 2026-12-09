/* This is library Source for module HC-SR04 (Ultrasonic Sensor) */
/* Author: Trần Lê Nhật Đoan */
/*------------------------------------------*/

/* Include Constants */
#include "HCSR04.h"
#include <stddef.h>
#include <stdbool.h>

/* Check error pointer */
static bool hcsr04_handle_is_valid(const HCSR04_HandleTypeDef *eye) {
    return (eye != NULL);
}

static bool hcsr04_config_is_valid(const HCSR04_ConfigTypeDef *cfg)
{
    return (cfg != NULL) &&
           (cfg->trig_port != NULL) && (cfg->timer != NULL) &&
           (cfg->write_trig != NULL) &&
           (cfg->delay_us != NULL) &&
           (cfg->get_time_us != NULL);
}

/* Initialization and Control API */
HCSR04_StatusTypeDef HCSR04_Init(HCSR04_HandleTypeDef *eye,
                                 const HCSR04_ConfigTypeDef *cfg)
{
    if (!hcsr04_handle_is_valid(eye) || !hcsr04_config_is_valid(cfg)) {
        return HCSR04_ERROR;
    }

    eye->config = *cfg;
    eye->unit   = HCSR04_CM;
    eye->distance = 0.0f;

    return HCSR04_OK;
}

HCSR04_StatusTypeDef HCSR04_SetUnit(HCSR04_HandleTypeDef *eye, HCSR04_UnitTypeDef unit) {
    if( !hcsr04_handle_is_valid(eye)) {
        return HCSR04_ERROR;
    }
    if( (unit != HCSR04_MM) && (unit != HCSR04_CM) && 
        (unit != HCSR04_DM) && (unit != HCSR04_M)) {
            return HCSR04_ERROR;
        }
    eye->unit = unit;
    return HCSR04_OK;
}

HCSR04_StatusTypeDef HCSR04_Trigger(HCSR04_HandleTypeDef *eye, HCSR04_TriggerTypeDef tri) {
    if( !hcsr04_handle_is_valid(eye)) {
        return HCSR04_ERROR;
    }

    if (tri == HCSR04_TRIG_OFF) {
        eye->config.write_trig(eye->config.trig_port, eye->config.trig_pin, HCSR04_TRIG_OFF);
        return HCSR04_OK;
    }
    if (tri != HCSR04_TRIG_ON) {
        return HCSR04_ERROR;
    }

    if (eye->data.status == HCSR04_UNREADY) { return HCSR04_UNREADY; }
    if (eye->data.status == HCSR04_BUSY)    { return HCSR04_BUSY; }

    eye->data.new_data     = 0U;
    eye->data.pulse_us     = 0U;
    eye->data.trig_time_us = eye->config.get_time_us(eye->config.timer);
    eye->data.status       = HCSR04_BUSY;
    
    eye->config.write_trig(eye->config.trig_port, eye->config.trig_pin, HCSR04_TRIG_ON);
    eye->config.delay_us(eye->config.timer, HCSR04_TRIGGER_US);
    eye->config.write_trig(eye->config.trig_port, eye->config.trig_pin, HCSR04_TRIG_OFF);
    return HCSR04_OK;
}

HCSR04_StatusTypeDef HCSR04_ReadData(HCSR04_HandleTypeDef *eye, float *distance_d)
{
    if (!hcsr04_handle_is_valid(eye) || (distance_d == NULL)) {
        return HCSR04_ERROR;
    }

    if (eye->data.status == HCSR04_BUSY) {
        uint32_t elapsed = eye->config.get_time_us(eye->config.timer)
                         - eye->data.trig_time_us;
        if (elapsed >= eye->config.timeout_us) {
            eye->data.status = HCSR04_TIMEOUT;
            return HCSR04_TIMEOUT;
        }
        return HCSR04_BUSY;
    }

    if (eye->data.status == HCSR04_DONE_INPUT) {
        uint32_t pulse = eye->data.pulse_us;
        float cm = (float)pulse / HCSR04_US_PER_CM;

        if (cm < HCSR04_MIN_DISTANCE_CM || cm > HCSR04_MAX_DISTANCE_CM) {
            eye->data.new_data = 0U;
            eye->data.status   = HCSR04_OK;
            return HCSR04_ERROR;
        }

        float result;
        switch (eye->config.unit) {
            case HCSR04_MM: result = cm * 10.0f;  break;
            case HCSR04_CM: result = cm;          break;
            case HCSR04_DM: result = cm / 10.0f;  break;
            case HCSR04_M:  result = cm / 100.0f; break;
            default:
                eye->data.status = HCSR04_OK;
                return HCSR04_ERROR;
        }

        *distance_d             = result;
        eye->data.new_distance  = result;
        eye->data.new_data      = 0U;
        eye->data.status        = HCSR04_OK;
        return HCSR04_OK;
    }

    return eye->data.status;
}