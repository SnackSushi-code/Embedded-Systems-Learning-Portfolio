
#include "mp_supported_mcu.h"
#include <stdint.h>
#include <stdbool.h>

uint8_t uart2_rxBuffer[10];

bool bias_calibration = false;
bool zero_gyro_z = false;
bool scale_calibration = false;
bool print_result = false;
bool simulation_requested = false;

void mp_app(void)
{
#if defined(GYRO_Z)
    extern void mp_gyro_z_app(void);
    printf("\n*** GYRO Z APPLICATION SELECTED ***\n");
    mp_gyro_z_app();
#else
    extern void mp_acc_app(void);
    mp_acc_app();
#endif
}
