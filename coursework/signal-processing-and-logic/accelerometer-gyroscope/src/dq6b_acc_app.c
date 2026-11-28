#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "main.h"
#include "mp_uart_redirect.h"
#include "dq6b_imu_api.h"

extern uint8_t uart2_rxBuffer[];
extern bool print_result;

// jhl: main.h includes the following header file related to the motion sensor:
// stm32l562e_discovery_motion_sensors.h in
// STM32Cube_FW_L5_V1.5.0\Drivers\BSP\STM32L562E-DK

void mp_acc_app(void) {
    printf("\nRunning dq6b Accelerator App:---\n\n");

    HAL_UART_Receive_IT(&huart2, uart2_rxBuffer, 1); // Read 1 byte only

    float acce[3];
    uint32_t acce_tick;

    imu_init();
    printf("Ready to accept command p or P to print results: \n\n");

    while (1) {
        acce_tick = HAL_GetTick();
        imu_read_acce(acce);

        if (print_result) {
            printf("Acce at: %10ld ms: ", acce_tick);
            printf("X = %8.2f, Y = %8.2f, Z = %8.2f\n", acce[0], acce[1],
                    acce[2]);

            print_result = false;
        }
    }
}
