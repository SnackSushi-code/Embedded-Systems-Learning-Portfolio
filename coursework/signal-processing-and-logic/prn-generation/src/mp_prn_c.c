#include <stddef.h>
#include "mp_prn_c.h"
#include "mp_sum_of_1s.h"


int poly1[] = {3, 4};
int poly2[] = {3, 10};
int poly_n = 2;
uint32_t prn_reg;

static uint32_t reg_mask;   // mask to limit PRN register value
static uint32_t tap_mask;   // mask for taps (each tap is 1)

// Initializing the PRN register---dereferenced prn_reg

__attribute__((weak))
uint32_t mp_prn_ini_c(uint32_t *prn_reg, int *poly, int poly_n) {

    if (prn_reg == NULL || poly == NULL || poly_n <= 0) {
        return 0U;
    }

    int width = 0;

    for (int i = 0; i < poly_n; i++) {
        if (poly[i] > width) {
            width = poly[i];
        }
    }

    if (width <= 0 || width > 32) {
        return 0U;
    }

    if (width == 32) {
        reg_mask = UINT32_MAX;
    } else {
        reg_mask = (1U << width) - 1U;
    }

    *prn_reg = reg_mask;

    return reg_mask;
}


// Building the tap mask from poly and poly_n

__attribute__((weak))
uint32_t mp_prn_tap_mask_c(int *poly, int poly_n) {

    if (poly == NULL || poly_n <= 0) {
        return 0U;
    }

    tap_mask = 0U;

    for (int i = 0; i < poly_n; i++) {

        if (poly[i] <= 0 || poly[i] > 32) {
            tap_mask = 0U;
            return 0U;
        }

        tap_mask |= (1U << (poly[i] - 1));
    }

    return tap_mask;
}

// Generating the output bit and updating prn_reg

__attribute__((weak))
bool mp_prn_gen_c(uint32_t *prn_reg) {

    if (prn_reg == NULL) {
        return false;
    }

    // Get the most significant bit before shifting.
    uint32_t msb_mask = (reg_mask + 1U) >> 1;
    bool output = ((*prn_reg & msb_mask) != 0U);

    // Calculate feedback using the parity of the tapped bits.
    uint32_t tapped_bits = (*prn_reg & tap_mask);
    uint32_t feedback = mp_sum_of_1s(tapped_bits) & 1U;

    // Shift left, restrict register width, and insert feedback.
    *prn_reg = ((*prn_reg << 1U) & reg_mask) | feedback;

    return output;
}

