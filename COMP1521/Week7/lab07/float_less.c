// Compare 2 floats using bit operations only

#include <stdint.h>
#include <stdlib.h>
#include <assert.h>

#include "floats.h"

float_components_t float_bits(uint32_t f) {
    float_components_t result;
    result.sign     = (f & 0x80000000) >> 31;
    result.exponent = (f & 0x7F800000) >> 23;
    result.fraction = (f & 0x007FFFFF);
    return result;
}

int is_nan(float_components_t f) {
    return (f.exponent == 0xFF) && (f.fraction != 0);
}

int is_zero(float_components_t f) {
    return (f.exponent == 0) && (f.fraction == 0);
}

// float_less is given the bits of 2 floats bits1, bits2 as a uint32_t
// and returns 1 if bits1 < bits2, 0 otherwise
// 0 is return if bits1 or bits2 is Nan
// only bit operations and integer comparisons are used
uint32_t float_less(uint32_t bits1, uint32_t bits2) {
    float_components_t f1 = float_bits(bits1);
    float_components_t f2 = float_bits(bits2);

    // Case 1: either is NaN → always return 0
    if (is_nan(f1) || is_nan(f2)) {
        return 0;
    }

    // Case 2: both are zero → +0 and -0 are equal, return 0
    // (-0 < +0 is false, +0 < -0 is false)
    if (is_zero(f1) && is_zero(f2)) {
        return 0;
    }

    // Case 3: different signs
    // negative is always less than positive
    // sign=1 means negative, sign=0 means positive
    if (f1.sign != f2.sign) {
        return f1.sign > f2.sign; // 
    }

    // Case 4: both positive (sign=0)
    // larger bit pattern = larger number
    if (f1.sign == 0) {
        return bits1 < bits2;
    }

    // Case 5: both negative (sign=1)
    // larger bit pattern = SMALLER number 
    return bits1 > bits2;
}
