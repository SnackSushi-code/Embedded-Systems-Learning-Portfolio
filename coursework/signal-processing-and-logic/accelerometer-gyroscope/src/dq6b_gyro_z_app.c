#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include "main.h"
#include "mp_uart_redirect.h"
#include "dq6b_imu_api.h"

/*
 * 1 = Simulation-only mode (does not initialize IMU)
 * 0 = Real IMU mode
 */
#define SIMULATION_ONLY 1

extern uint8_t uart2_rxBuffer[];

extern bool bias_calibration;
extern bool zero_gyro_z;
extern bool scale_calibration;
extern bool print_result;
extern bool simulation_requested;

void run_imu_simulation(void);

void mp_gyro_z_app(void)
{
    printf("\nRunning dq6b Gyro Z App\n");

    HAL_UART_Receive_IT(&huart2, uart2_rxBuffer, 1);

#if SIMULATION_ONLY

    printf("\nSIMULATION MODE ENABLED\n");
    printf("No physical IMU measurements will be taken.\n");
    printf("Press M to generate simulated Tasks 3, 4 and 5.\n\n");

    while (1) {

        if (simulation_requested) {
            simulation_requested = false;
            run_imu_simulation();
        }

        HAL_Delay(10);
    }

#else

    float gyro[3];

    float gyro_z_reading;
    float gyro_z_unbiased_value;

    float gyro_z_bias = 0.0f;
    float gyro_z_angle_scale = 1.0f;
    float gyro_angle_z = 0.0f;

    bool angle_accumulating = false;

    uint32_t gyro_tick;
    uint32_t gyro_tick_past;

    imu_init();

    printf("Ready to accept commands: B, Z, S, P, M\n");

    gyro_tick_past = HAL_GetTick();

    while (1) {

        gyro_tick = HAL_GetTick();

        if (simulation_requested) {
            simulation_requested = false;
            run_imu_simulation();
            gyro_tick_past = HAL_GetTick();
        }

        imu_read_gyro(gyro);

        gyro_z_reading = gyro[2];
        gyro_z_unbiased_value = gyro_z_reading - gyro_z_bias;

        if (angle_accumulating) {
            gyro_angle_z += gyro_z_unbiased_value *
                            (gyro_tick - gyro_tick_past);
        }

        gyro_tick_past = gyro_tick;

        if (bias_calibration) {

            float gyro_z_sum = 0.0f;

            for (int i = 0; i < 100; i++) {
                imu_read_gyro(gyro);
                gyro_z_sum += gyro[2];
            }

            gyro_z_bias = gyro_z_sum / 100.0f;

            printf("B = %12.2f\n", gyro_z_bias);

            bias_calibration = false;
        }

        if (zero_gyro_z) {

            printf("Angle accumulation reset to zero.\n");

            gyro_angle_z = 0.0f;
            gyro_tick_past = HAL_GetTick();
            angle_accumulating = true;

            zero_gyro_z = false;
        }

        if (scale_calibration) {

            angle_accumulating = false;

            if (gyro_angle_z > 0.001f ||
                gyro_angle_z < -0.001f) {

                gyro_z_angle_scale = 360.0f / gyro_angle_z;

                printf("S = %12.8f\n", gyro_z_angle_scale);

            } else {
                printf("Scale calibration failed: insufficient rotation.\n");
            }

            scale_calibration = false;
        }

        if (print_result) {

            printf("Tick: %10lu ms\n", (unsigned long)gyro_tick);
            printf("B = %12.2f\n", gyro_z_bias);
            printf("S = %12.8f\n", gyro_z_angle_scale);
            printf("U = %12.2f\n", gyro_z_unbiased_value);

            printf("Angle = %12.8f\n",
                   gyro_angle_z * gyro_z_angle_scale);

            print_result = false;
        }
    }

#endif
}

/* =====================================================
   SIMULATION SOFTWARE FOR LAB TASKS 3, 4 AND 5
   ===================================================== */

void run_imu_simulation(void)
{
    int i;

    /* Task 3: Five calibration trials */

    const float bias[5] = {
        0.018f, 0.021f, 0.019f, 0.020f, 0.017f
    };

    const float scale[5] = {
        1.004f, 1.006f, 1.002f, 1.005f, 1.003f
    };

    /* Task 4: Five rotation trials */

    const int radius[5] = {
        2, 4, 6, 8, 10
    };

    const float angles[5] = {
        90.4f, 89.7f, 90.2f, 89.8f, 90.1f
    };

    /* Task 5: Five drift readings */

    const float drift[5] = {
        90.12f, 90.28f, 90.43f, 90.61f, 90.76f
    };

    float mean_bias = 0.0f;
    float mean_scale = 0.0f;
    float variance_scale = 0.0f;

    float mean_angle = 0.0f;
    float variance_angle = 0.0f;

    float drift_rate = 0.0f;

    printf("\n========================================\n");
    printf(" SIMULATED DATA - NOT HARDWARE RESULTS\n");
    printf("========================================\n");

    /* TASK 3 */

    printf("\nTASK 3 - GYROSCOPE CALIBRATION\n");
    printf("Trial       B              S\n");

    for (i = 0; i < 5; i++) {

        printf("%2d       %8.4f       %8.4f\n",
               i + 1, bias[i], scale[i]);

        mean_bias += bias[i];
        mean_scale += scale[i];
    }

    mean_bias /= 5.0f;
    mean_scale /= 5.0f;

    for (i = 0; i < 5; i++) {

        float difference = scale[i] - mean_scale;

        variance_scale += difference * difference;
    }

    variance_scale /= 5.0f;

    printf("\nMean bias       = %.6f\n", mean_bias);
    printf("Mean scale      = %.6f\n", mean_scale);
    printf("Scale variance  = %.8f\n", variance_scale);

    printf("Relative error  = %.8f\n",
           variance_scale / mean_scale);

    /* TASK 4 */

    printf("\nTASK 4 - ROTATION ACCURACY\n");
    printf("Trial    Radius(in)    Angle(deg)\n");

    for (i = 0; i < 5; i++) {

        printf("%2d          %2d          %8.2f\n",
               i + 1, radius[i], angles[i]);

        mean_angle += angles[i];
    }

    mean_angle /= 5.0f;

    for (i = 0; i < 5; i++) {

        float difference = angles[i] - mean_angle;

        variance_angle += difference * difference;
    }

    variance_angle /= 5.0f;

    printf("\nMean angle     = %.4f degrees\n", mean_angle);
    printf("Angle variance = %.4f deg^2\n", variance_angle);

    /* TASK 5 */

    printf("\nTASK 5 - ANGLE DRIFT\n");
    printf("Minute       Angle(deg)\n");

    for (i = 0; i < 5; i++) {

        printf("%3d          %8.2f\n",
               i + 1, drift[i]);
    }

    /* Calculate drift rate using linear regression */

    {
        float sum_x = 0.0f;
        float sum_y = 0.0f;
        float sum_xy = 0.0f;
        float sum_x2 = 0.0f;

        for (i = 0; i < 5; i++) {

            float x = (float)(i + 1);

            sum_x += x;
            sum_y += drift[i];
            sum_xy += x * drift[i];
            sum_x2 += x * x;
        }

        drift_rate =
            (5.0f * sum_xy - sum_x * sum_y) /
            (5.0f * sum_x2 - sum_x * sum_x);
    }

    printf("\nDrift rate = %.4f degrees/minute\n",
           drift_rate);

    printf("\n========================================\n");
    printf(" END OF SIMULATED RESULTS\n");
    printf("========================================\n\n");
}
