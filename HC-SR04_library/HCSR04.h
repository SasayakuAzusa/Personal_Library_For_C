/* This is library Header for module HC-SR04 (Ultrasonic Sensor) */
/* Author: Trần Lê Nhật Đoan */
/*------------------------------------------*/

#pragma once

/* Include Libraries */
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Constants definition */
#define HCSR04_MAX_DISTANCE_CM    400U    // cm
#define HCSR04_MIN_DISTANCE_CM    2U      // cm
#define HCSR04_EFFECT_ANGLE_DEG   7.5f    // degree (half-angle)
#define HCSR04_MAX_ANGLE_DEG      15.0f   // degree (half-angle)
#define HCSR04_RESOLUTION_CM      0.3f    // cm
#define HCSR04_TRIGGER_US         10U     // us
#define HCSR04_US_PER_CM          58.0f

/** @brief Logic Definition */
typedef enum {
    HCSR04_OK = 0,
    HCSR04_UNREADY,
    HCSR04_BUSY,
    HCSR04_TIMEOUT,
    HCSR04_ERROR,
    HCSR04_DATA_READY,
    HCSR04_NO_DATA
} HCSR04_StatusTypeDef;

typedef enum {
    HCSR04_MM   = 0x01U,    //mm
    HCSR04_CM   = 0x02U,    //cm
    HCSR04_DM   = 0x03U,    //dm
    HCSR04_M    = 0x04U,    //m
} HCSR04_UnitTypeDef;

typedef enum {
    HCSR04_TRIG_ON      = 0x01U,    // Turn on trigger
    HCSR04_TRIG_OFF     = 0x00U,    // Turn off trigger
} HCSR04_TriggerTypeDef;

typedef enum {
    HCSR04_ECHO_LOW     = 0x00U,    // Low status of echo pin
    HCSR04_ECHO_HIGH    = 0x01U,    // High status of echo pin
} HCSR04_EchoTypeDef;

typedef struct {
    void *trig_port;
    uint16_t trig_pin;
    void *echo_port;
    uint16_t echo_pin;
    void *timer;
    uint32_t timeout_us;

    HCSR04_UnitTypeDef unit;

    void     (*write_trig)(void *port, uint16_t pin, uint8_t level);
    uint8_t  (*read_echo)(void *port, uint16_t pin);
    void     (*delay_us)(uint32_t us);
    uint32_t (*get_time_us)(void);
} HCSR04_ConfigTypeDef;

typedef struct {
    HCSR04_StatusTypeDef    status;
    uint32_t                pulse_us;
    uint8_t                 new_data;
    uint32_t                trig_time_us;
    uint8_t                 echo_started;
    uint32_t                echo_start_us;
    float                   latest_distance;
} HCSR04_DataTypeDef;

typedef struct {
    HCSR04_ConfigTypeDef    config;
    HCSR04_DataTypeDef      data;
} HCSR04_HandleTypeDef;

/* Initialization and Operation Prototypes */
HCSR04_StatusTypeDef HCSR04_Init(HCSR04_HandleTypeDef *eye, const HCSR04_ConfigTypeDef *cfg);
HCSR04_StatusTypeDef HCSR04_ReadData(HCSR04_HandleTypeDef *eye, float *distance_d);
HCSR04_StatusTypeDef HCSR04_SetUnit(HCSR04_HandleTypeDef *eye, HCSR04_UnitTypeDef unit);
HCSR04_StatusTypeDef HCSR04_Trigger(HCSR04_HandleTypeDef *eye, HCSR04_TriggerTypeDef tri);
HCSR04_StatusTypeDef HCSR04_Reset(HCSR04_HandleTypeDef *eye);
HCSR04_StatusTypeDef HCSR04_Task(HCSR04_HandleTypeDef *eye);

#ifdef __cplusplus
}
#endif
