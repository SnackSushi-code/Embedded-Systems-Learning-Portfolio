#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "main.h"
#include "mp_uart_redirect.h"
#include "stm32l562e_discovery_motion_sensors.h"



void imu_init(void)
{
    int32_t status;

    printf("\nInitializing Accelerometer...\n");

    status = BSP_MOTION_SENSOR_Init(0, MOTION_ACCELERO);

    printf("Accelerometer Init Status: %ld\n", (long)status);

    if (status != BSP_ERROR_NONE) {
        printf("Accelerometer initialization failed!\n");
        Error_Handler();
    }

    status = BSP_MOTION_SENSOR_Enable(0, MOTION_ACCELERO);

    printf("Accelerometer Enable Status: %ld\n", (long)status);

    if (status != BSP_ERROR_NONE) {
        printf("Accelerometer enable failed!\n");
        Error_Handler();
    }

    HAL_Delay(1000);

    printf("Accelerometer Ready!\n");
}


void imu_read_acce(float *acce) {
    BSP_MOTION_SENSOR_AxesRaw_t axesRaw;
    int32_t status = BSP_MOTION_SENSOR_GetAxesRaw(0, MOTION_ACCELERO, &axesRaw);
    if (status != BSP_ERROR_NONE) {
        printf("Wrong reading from Accelerometer. \n");
        Error_Handler();
    }

    acce[0] = 1.0 * axesRaw.x;
    acce[1] = 1.0 * axesRaw.y;
    acce[2] = 1.0 * axesRaw.z;
}

void imu_read_gyro(float *gyro) {
    BSP_MOTION_SENSOR_Axes_t axes;
    int32_t status = BSP_MOTION_SENSOR_GetAxes(0, MOTION_GYRO, &axes);
    if (status != BSP_ERROR_NONE) {
        printf("Wrong reading from Gyroscope. \n");
        Error_Handler();
    }

    gyro[0] = 1.0 * axes.x;
    gyro[1] = 1.0 * axes.y;
    gyro[2] = 1.0 * axes.z;
}
