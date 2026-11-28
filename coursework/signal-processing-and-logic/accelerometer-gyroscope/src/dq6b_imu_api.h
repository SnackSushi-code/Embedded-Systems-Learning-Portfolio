#pragma once

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdio.h>
#include "main.h"
#include "mp_uart_redirect.h"
#include "stm32l562e_discovery_motion_sensors.h"

void imu_init(void); 
void imu_read_acce(float *acce);
void imu_read_gyro(float *gyro);

#ifdef __cplusplus
}
#endif /* __cplusplus */
