
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "main.h"
#include "mp_uart_redirect.h"

extern bool bias_calibration;
extern bool print_result;
extern bool zero_gyro_z;
extern bool scale_calibration;
extern bool simulation_requested;

extern uint8_t uart2_rxBuffer[];

const char err_pmpt[] = "\nCommand not supported.";

__attribute__((weak))
void dq6b_uart_callback(void)
{
    uint8_t new_input = uart2_rxBuffer[0];

#if defined(GYRO_Z)

    // TASK 2: Bias calibration command
    if (new_input == 'b' || new_input == 'B') {
        bias_calibration = true;
        printf("Bias calibration command recognized.\n");
    }

    // TASK 2: Zero gyro angle command
    else if (new_input == 'z' || new_input == 'Z') {
        zero_gyro_z = true;
        printf("Zero-angle command recognized.\n");
    }

    // TASK 2: Scale calibration command
    else if (new_input == 's' || new_input == 'S') {
        scale_calibration = true;
        printf("Scale calibration command recognized.\n");
    }

    // TASK 2: Print readings command
    else if (new_input == 'p' || new_input == 'P') {
        print_result = true;
        printf("Print command recognized.\n");
    }

    // TASK 1: SIMULATION CODE
    // Prints illustrative accelerometer values.
    // These are NOT measurements from the physical IMU.
    else if (new_input == 'a' || new_input == 'A') {

        printf("\n========================================\n");
        printf("TASK 1 - SIMULATED AXIS IDENTIFICATION\n");
        printf("SIMULATED DATA - NOT HARDWARE RESULTS\n");
        printf("========================================\n\n");

        printf("Orientation       X       Y       Z\n");
        printf("----------------------------------------\n");
        printf("Flat             0.02    0.01    1.00\n");
        printf("Tilt X           0.98    0.01    0.02\n");
        printf("Tilt Y           0.01    0.99    0.02\n");
        printf("Inverted         0.02    0.01   -1.00\n");

        printf("\nThese values are illustrative examples only.\n");
        printf("Actual IMU-to-board axis mapping was not verified.\n");
        printf("The controller IMU could not be initialized.\n\n");
    }

    // SIMULATION CODE: Starts simulated Tasks 3, 4, and 5
    else if (new_input == 'm' || new_input == 'M') {
        simulation_requested = true;
        printf("Simulation requested for Tasks 3, 4, and 5.\n");
    }

    else {
        printf("%s\n", err_pmpt);
    }

#else

    // Accelerometer configuration: print command
    if (new_input == 'p' || new_input == 'P') {
        print_result = true;
    }
    else {
        printf("%s\n", err_pmpt);
    }

#endif

    // Re-enable UART reception for the next character
    HAL_UART_Receive_IT(&huart2, uart2_rxBuffer, 1);
}


void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART2) {
        dq6b_uart_callback();
    }
}
