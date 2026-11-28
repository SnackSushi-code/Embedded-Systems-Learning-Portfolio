/**
  ******************************************************************************
  * @file    motion_sensor.c
  * @author  MCD Application Team
  * @brief   This example code shows how to use the motion sensor feature in the 
  *          BSP driver
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2019 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "stdio.h"
#include "string.h"
#include "stm32l562e_discovery_motion_sensors.h"
#include "mp_uart_redirect.h"

// jhl: main.h includes the following header file related to the motion sensor:
// stm32l562e_discovery_motion_sensors.h in 
// STM32Cube_FW_L5_V1.5.0\Drivers\BSP\STM32L562E-DK
// Note that stm32l562e_discovery_motion_sensors.c is saved in the same folder

void MotionSensor_demo(void) {
    BSP_MOTION_SENSOR_Axes_t         axes;
    BSP_MOTION_SENSOR_AxesRaw_t      axesRaw;
    int32_t status = BSP_ERROR_NONE;

  /*************************/
  /* Test of Accelerometer */
  /*************************/

    /* Initialize function */
    if (BSP_MOTION_SENSOR_Init(0, MOTION_ACCELERO) != BSP_ERROR_NONE) {
        Error_Handler();
    }
    // 1. MOTION_ACCELERO is defined in stm32l562e_discovery_motion_sensors.h
    // 2. We may rewrite the above function to remove 0, the instance of I2C.

    /* Enable function */
    if (BSP_MOTION_SENSOR_Enable(0, MOTION_ACCELERO) != BSP_ERROR_NONE) {
        Error_Handler();
    }

    /* Initialize function */
    if (BSP_MOTION_SENSOR_Init(0, MOTION_GYRO) != BSP_ERROR_NONE) {
        Error_Handler();
    }

    /* Enable function */
    if (BSP_MOTION_SENSOR_Enable(0, MOTION_GYRO) != BSP_ERROR_NONE) {
        Error_Handler();
    }

    while (1) { //

    /* GetAxes function */
    printf("Accelerometer info: \n");
    for (int i = 0; i < 10; i++) {
        status = BSP_MOTION_SENSOR_GetAxes(0, MOTION_ACCELERO, &axes);
        if (status != BSP_ERROR_NONE) {
            Error_Handler();
        }
        status = BSP_MOTION_SENSOR_GetAxesRaw(0, MOTION_ACCELERO, &axesRaw);
        if (status != BSP_ERROR_NONE) {
            Error_Handler();
        }
//        printf("X = %ld  ", (signed long)axes.x);
//        printf("Y = %ld  ", (signed long)axes.y);
//        printf("Z = %ld  ", (signed long)axes.z);
//        printf("Xraw = %d  ", axesRaw.x);
//        printf("Yraw = %d  ", axesRaw.y);
//        printf("Zraw = %d  \n", axesRaw.z);
//        HAL_Delay(500);
          printf("X = %8d  ", axesRaw.x);
          printf("Y = %8d  ", axesRaw.y);
          printf("Z = %8d  \n", axesRaw.z);
    }

   //  Will put the data in one line so that it will be easier to see.

//    HAL_Delay(1000);
//
//    /* Disable function */
//    if (BSP_MOTION_SENSOR_Disable(0, MOTION_ACCELERO) != BSP_ERROR_NONE) {
//        Error_Handler();
//    }
//
//    /* De-initialize function */
//    if (BSP_MOTION_SENSOR_DeInit(0) != BSP_ERROR_NONE) {
//        Error_Handler();
//    }

  /*********************/
  /* Test of Gyroscope */
  /*********************/


    /* GetAxes function */
    printf("Gyroscope info--------------------------------------------------: \n");
    for (int i = 0; i < 10; i++) {
        status = BSP_MOTION_SENSOR_GetAxes(0, MOTION_GYRO, &axes);
        if (status != BSP_ERROR_NONE) {
            Error_Handler();
        }
        status = BSP_MOTION_SENSOR_GetAxesRaw(0, MOTION_GYRO, &axesRaw);
        if (status != BSP_ERROR_NONE) {
            Error_Handler();
        }
        printf("X = %8ld  ", (signed long)axes.x);
        printf("Y = %8ld  ", (signed long)axes.y);
        printf("Z = %8ld  \n", (signed long)axes.z);
//        printf("X = %ld  ", (signed long)axes.x);
//        printf("Y = %ld  ", (signed long)axes.y);
//        printf("Z = %ld  ", (signed long)axes.z);
//        printf("Xraw = %d  ", axesRaw.x);
//        printf("Yraw = %d  ", axesRaw.y);
//        printf("Zraw = %d  \n", axesRaw.z);
        HAL_Delay(10);
    }
    HAL_Delay(200);
    } //

    /* Disable function */
    if (BSP_MOTION_SENSOR_Disable(0, MOTION_GYRO) != BSP_ERROR_NONE) {
        Error_Handler();
    }
  
    /* De-initialize function */
    if (BSP_MOTION_SENSOR_DeInit(0) != BSP_ERROR_NONE) {
        Error_Handler();
    }
}
