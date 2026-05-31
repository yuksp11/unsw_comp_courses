#include "float_exp.h"

// given the 32 bits of a float return the exponent
uint32_t float_exp(uint32_t f) {

    uint32_t result = f & 0b01111111100000000000000000000000;

    return result >> 23;
}
