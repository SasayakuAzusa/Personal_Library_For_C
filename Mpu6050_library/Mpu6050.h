/* This is labrary Header for module MPU6050 (accelerated module) */
/* Author: Trần Lê Nhật Đoan */
/*------------------------------------------*/

#pragma once

/* Includes libraries */
#include <stdint.h>
#include <stdbool.h>

/* Define Constants */
#define MPU6050_DEFAULT_ADDRESS         0x68U   /*!< Default MPU6050 address (AD0 = GND) */
#define MPU6050_ALTERNATE_ADDRESS       0x69U   /*!< Alternate MPU6050 address (AD0 = VCC) */
#define MPU6050_DEFAULT_WHO_AM_I_ID     0x68U   /*!< Expected return default address value */
#define MPU6050_ALTERNATE_WHO_AM_I_ID   0x69U   /*!< Expected return alternate address value */

/* Exported Types */
/**
 * @brief MPU6050 Internal Register Map.
 *        Used to address internal hardware registers via I2C read/write commands.
 */
typedef enum {
    MPU6050_REG_SMPLRT_DIV          = 0x19U,    /*!< Sample rate divider */
    MPU6050_REG_CONFIG              = 0x1AU,    /*!< Configuration */
    MPU6050_REG_GYRO_CONFIG         = 0x1BU,    /*!< Gyroscope configuration */
    MPU6050_REG_ACCEL_CONFIG        = 0x1CU,    /*!< Accelerometer configuration */
    MPU6050_REG_FIFO_EN             = 0x23U,    /*!< FIFO (First-in first-out) enable */
    MPU6050_REG_INT_PIN_CFG         = 0x37U,    /*!< Interrupt PIN / Bypass enable configuration */
    MPU6050_REG_INT_ENABLE          = 0x38U,    /*!< Interrupt enable */
    MPU6050_REG_INT_STATUS          = 0x3AU,    /*!< Interrupt status */

    MPU6050_REG_ACCEL_XOUT_H        = 0x3BU,    /*!< Accelerometer X-axis (high-byte) measurement */
    MPU6050_REG_ACCEL_XOUT_L        = 0x3CU,    /*!< Accelerometer X-axis (low-byte) measurement */
    MPU6050_REG_ACCEL_YOUT_H        = 0x3DU,    /*!< Accelerometer Y-axis (high-byte) measurement */
    MPU6050_REG_ACCEL_YOUT_L        = 0x3EU,    /*!< Accelerometer Y-axis (low-byte) measurement */
    MPU6050_REG_ACCEL_ZOUT_H        = 0x3FU,    /*!< Accelerometer Z-axis (high-byte) measurement */
    MPU6050_REG_ACCEL_ZOUT_L        = 0x40U,    /*!< Accelerometer Z-axis (low-byte) measurement */
    MPU6050_REG_TEMP_OUT_H          = 0x41U,    /*!< Temperature (high-byte) measurement */
    MPU6050_REG_TEMP_OUT_L          = 0x42U,    /*!< Temperature (low-byte) measurement */
    MPU6050_REG_GYRO_XOUT_H         = 0x43U,    /*!< Gyroscope X-axis (high-byte) measurement */
    MPU6050_REG_GYRO_XOUT_L         = 0x44U,    /*!< Gyroscope X-axis (low-byte) measurement */
    MPU6050_REG_GYRO_YOUT_H         = 0x45U,    /*!< Gyroscope Y-axis (high-byte) measurement */
    MPU6050_REG_GYRO_YOUT_L         = 0x46U,    /*!< Gyroscope Y-axis (low-byte) measurement */
    MPU6050_REG_GYRO_ZOUT_H         = 0x47U,    /*!< Gyroscope Z-axis (high-byte) measurement */
    MPU6050_REG_GYRO_ZOUT_L         = 0x48U,    /*!< Gyroscope Z-axis (low-byte) measurement */
    
    MPU6050_REG_SIGNAL_PATH_RESET   = 0x68U,    /*!< Signal path reset */
    MPU6050_REG_USER_CTRL           = 0x6AU,    /*!< User control */
    MPU6050_REG_PWR_MGMT_1          = 0x6BU,    /*!< Power management 1 */
    MPU6050_REG_PWR_MGMT_2          = 0x6CU,    /*!< Power management 2 */
    MPU6050_REG_FIFO_COUNT_H        = 0x72U,    /*!< FIFO count (high-byte) */
    MPU6050_REG_FIFO_COUNT_L        = 0x73U,    /*!< FIFO count (low-byte) */
    MPU6050_REG_FIFO_R_W            = 0x74U,    /*!< FIFO read write */
    MPU6050_REG_WHO_AM_I            = 0x75U     /*!< Who am I */
} MPU6050_RegisterTypeDef;

/**
 * @brief External frame synchronization (EXT_SYNC_SET) config.
 *        Used in CONFIG register to synchronize data sampling with external sources.
 */
typedef enum {
    MPU6050_EXT_SYNC_SET_DISABLE        = 0x00U,    /*!< Input disable */
    MPU6050_EXT_SYNC_SET_TEMP_OUT_L     = 0x01U,    /*!< FSYNC bit location on TEMP_OUT_L[0] */
    MPU6050_EXT_SYNC_SET_GYRO_XOUT_L    = 0x02U,    /*!< FSYNC bit location on GYRO_XOUT_L[0] */
    MPU6050_EXT_SYNC_SET_GYRO_YOUT_L    = 0x03U,    /*!< FSYNC bit location on GYRO_YOUT_L[0] */
    MPU6050_EXT_SYNC_SET_GYRO_ZOUT_L    = 0x04U,    /*!< FSYNC bit location on GYTO_ZOUT_L[0] */
    MPU6050_EXT_SYNC_SET_ACCEL_XOUT_L   = 0x05U,    /*!< FYSNC bit location on ACCEL_XOUT_L[0] */
    MPU6050_EXT_SYNC_SET_ACCEL_YOUT_L   = 0x06U,    /*!< FSYNC bit location on ACCEL_YOUT_L[0] */
    MPU6050_EXT_SYNC_SET_ACCEL_ZOUT_L   = 0x07U,    /*!< FSYNC bit locaiont on ACCEL_ZOUT_L[0] */
} MPU6050_EXT_SYNC_SETTypeDef;

/**
 * @brief Clock Source (CLKSEL) config.
 *        Used in PWR_MGMT_1 register to select the system clock source.
 *        How to use: Pass to MPU6050_SetClockSource() during initialization.
 */
typedef enum {
    MPU6050_CLOCK_INTERNAL_8MHZ = 0x00U,    /*!< Internal 8MHz oscillator */
    MPU6050_CLOCK_PLL_XGYRO     = 0x01U,    /*!< PLL with X-axis gyroscope reference */
    MPU6050_CLOCK_PLL_YGYRO     = 0x02U,    /*!< PLL with Y-axis gyroscope reference */
    MPU6050_CLOCK_PLL_ZGYRO     = 0x03U,    /*!< PLL with Z-axis gyroscope reference */
    MPU6050_CLOCK_PLL_EXT32K    = 0x04U,    /*!< PLL with external 32.768kHz reference */
    MPU6050_CLOCK_PLL_EXT19M    = 0x05U,    /*!< PLL with external 19.2MHz reference */
    MPU6050_CLOCK_RESERVED      = 0x06U,    /*!< Reserved */
    MPU6050_CLOCK_KEEP_RESET    = 0x07U     /*!< Stops the clock and keeps the timing generator in reset */
} MPU6050_ClockSourceTypeDef;

/**
 * @brief Sleep Mode config.
 *        Used in PWR_MGMT_1 register to wake up or put the sensor into low power sleep mode.
 */
typedef enum {
    MPU6050_SLEEP_DISABLE = 0x00U,  /*!< Wake up the sensor */
    MPU6050_SLEEP_ENABLE  = 0x40U   /*!< Put the sensor into sleep mode */
} MPU6050_SleepModeTypeDef;

/**
 * @brief Digital Low Pass Filter (DLPF) config.
 *        Used in CONFIG register to filter out high-frequency noise.
 *        How to use: Pass to MPU6050_SetDLPF() based on expected vibration.
 */
typedef enum {
    /* ------------------------------------------------------------------------------------------------------------------------ */
    /* ---------------------------------|               Accelerometer       ||                Gyroscope                       | */
    /* ---------------------------------|-------------------------------------------------------------------------------------| */
    /* ---------------------------------|   Bandwidth (Hz)  |   Delay (ms)  ||  Bandwidth (Hz)  |   Delay (ms)  |   Fs (kHz)  | */
    MPU6050_DLPF_260HZ  = 0x00U,    /*!<|   260             |   0           ||  256             |   0.98        |   8         | */
    MPU6050_DLPF_184HZ  = 0x01U,    /*!<|   184             |   2.0         ||  188             |   1.9         |   1         | */
    MPU6050_DLPF_94HZ   = 0x02U,    /*!<|   94              |   3.0         ||  98              |   2.8         |   1         | */
    MPU6050_DLPF_44HZ   = 0x03U,    /*!<|   44              |   4.9         ||  42              |   4.8         |   1         | */
    MPU6050_DLPF_21HZ   = 0x04U,    /*!<|   21              |   8.5         ||  20              |   8.3         |   1         | */
    MPU6050_DLPF_10HZ   = 0x05U,    /*!<|   10              |   13.8        ||  10              |   13.4        |   1         | */
    MPU6050_DLPF_5HZ    = 0x06U     /*!<|   5               |   19.0        ||  5               |   18.6        |   1         | */
} MPU6050_DLPFTypeDef;

/**
 * @brief Accelerometer Full Scale Range Settings.
 *        Used in ACCEL_CONFIG register to set measurement limits.
 *        How to use: Pass to MPU6050_SetAccelRange() based on expected acceleration.
 */
typedef enum {
    MPU6050_ACCEL_RANGE_2G  = 0x00U, /*!< +/- 2g range (Highest precision) */
    MPU6050_ACCEL_RANGE_4G  = 0x08U, /*!< +/- 4g range */
    MPU6050_ACCEL_RANGE_8G  = 0x10U, /*!< +/- 8g range */
    MPU6050_ACCEL_RANGE_16G = 0x18U  /*!< +/- 16g range (Lowest precision, highest limit) */
} MPU6050_AccelRangeTypeDef;

/**
 * @brief Gyroscope Full Scale Range Settings.
 *        Used in GYRO_CONFIG register to set angular velocity limits.
 *        How to use: Pass to MPU6050_SetGyroRange() based on expected rotation speed.
 */
typedef enum {
    MPU6050_GYRO_RANGE_250  = 0x00U, /*!< +/- 250 deg/s range (Highest precision) */
    MPU6050_GYRO_RANGE_500  = 0x08U, /*!< +/- 500 deg/s range */
    MPU6050_GYRO_RANGE_1000 = 0x10U, /*!< +/- 1000 deg/s range */
    MPU6050_GYRO_RANGE_2000 = 0x18U  /*!< +/- 2000 deg/s range (Lowest precision, fastest rotation) */
} MPU6050_GyroRangeTypeDef;

/**
 * @brief Structure to store final physical values (Acceleration, Gyro, Temp).
 */
typedef struct {
    float accelX;   /*!< X-axis Acceleration (g) */
    float accelY;   /*!< Y-axis Acceleration (g) */
    float accelZ;   /*!< Z-axis Acceleration (g) */
    float gyroX;    /*!< X-axis Angular Velocity (deg/s) */
    float gyroY;    /*!< Y-axis Angular Velocity (deg/s) */
    float gyroZ;    /*!< Z-axis Angular Velocity (deg/s) */
    float temp;     /*!< Internal Temperature (Celsius) */
} MPU6050_DataTypeDef;

/**
 * @brief MPU6050 Main Object Handle Structure.
 */
typedef struct {
    /* --- Hardware Configuration --- */
    uint8_t                     deviceAddress;  /*!< I2C address (0x68 or 0x69 respectively AD0=GND or ADO=VCC) */
    int                         i2cFd;          /*!< I2C file descriptor from wiringPi */
    MPU6050_ClockSourceTypeDef  clockSource;    /*!< Chosen Clock Source */
    MPU6050_AccelRangeTypeDef   accelRange;     /*!< Chosen Accelerometer Range */
    MPU6050_GyroRangeTypeDef    gyroRange;      /*!< Chosen Gyroscope Range */
    MPU6050_DLPFTypeDef         dlpfConfig;     /*!< Chosen Digital Low-pass Filter mode */
    uint8_t                     sampleRateDiv;  /*!< Sample Rate Divisor (Rate = GyroRate / (1 + div)) */

    /* --- Internal Scaling Factors --- */
    float                       accelScaler;    /*!< Auto-calculated scaler for Accel conversion */
    float                       gyroScaler;     /*!< Auto-calculated scaler for Gyro conversion */

    /* --- Sensor Data Output --- */
    MPU6050_DataTypeDef         sensorData;     /*!< Nested struct containing latest physical raw values */

    /* --- Complementary Filter Output --- */
    float                       cmpAlpha;       /*!< Complementary Filter weight coefficient (e.g., 0.98) */
    float                       roll;           /*!< Output Roll angle (Degrees) */
    float                       pitch;          /*!< Output Pitch angle (Degrees) */
    float                       yaw;            /*!< Output Yaw angle (Degrees) */
} MPU6050_HandleTypeDef;

/* Function Prototypes ------------------------------------------------------ */
/* Initialization & Configuration API */
int  MPU6050_Init(MPU6050_HandleTypeDef *hmpu);
void MPU6050_SetSleepMode(MPU6050_HandleTypeDef *hmpu, MPU6050_SleepModeTypeDef sleepMode);
void MPU6050_SetClockSource(MPU6050_HandleTypeDef *hmpu, MPU6050_ClockSourceTypeDef clockSrc);
void MPU6050_SetAccelRange(MPU6050_HandleTypeDef *hmpu, MPU6050_AccelRangeTypeDef range);
void MPU6050_SetGyroRange(MPU6050_HandleTypeDef *hmpu, MPU6050_GyroRangeTypeDef range);
void MPU6050_SetDLPF(MPU6050_HandleTypeDef *hmpu, MPU6050_DLPFTypeDef dlpf);
void MPU6050_SetSampleRate(MPU6050_HandleTypeDef *hmpu, uint8_t rateDiv);

/* Full Data Reading API */
void MPU6050_ReadAll(MPU6050_HandleTypeDef *hmpu);
void MPU6050_ComputeRPY(MPU6050_HandleTypeDef *hmpu);