// Multiply a float by 2048 using bit operations only

#include <stdio.h>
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

int is_positive_infinity(float_components_t f) {
    return (f.sign == 0) && (f.exponent == 0xFF) && (f.fraction == 0);
}

int is_negative_infinity(float_components_t f) {
    return (f.sign == 1) && (f.exponent == 0xFF) && (f.fraction == 0);
}

int is_zero(float_components_t f) {
    return (f.exponent == 0) && (f.fraction == 0);
}

// float_2048 is given the bits of a float f as a uint32_t
// it uses bit operations and + to calculate f * 2048
// and returns the bits of this value as a uint32_t
//
// if the result is too large to be represented as a float +inf or -inf is returned
//
// if f is +0, -0, +inf or -inf, or Nan it is returned unchanged
//
// float_2048 assumes f is not a denormal number
//
uint32_t float_2048(uint32_t f) {
    float_components_t components = float_bits(f);

    if (is_nan(components) ||
        is_positive_infinity(components) ||
        is_negative_infinity(components) ||
        is_zero(components)) {
        return f;
    }

    // Multiply by 2048 = 2^11
    uint32_t new_exp = components.exponent + 11;

    // If exponent overflowed (>= 0xFF), return ±inf
    if (new_exp >= 0xFF) {
        // shifting the sign to most left position
        return (components.sign << 31) | 0x7F800000;
    }

    return (f & 0x807FFFFF) | (new_exp << 23);
}
