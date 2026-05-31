// Swap bytes of a short

#include <stdint.h>
#include <stdlib.h>
#include <assert.h>

// given uint16_t value return the value with its bytes swapped
uint16_t short_swap(uint16_t value) {
    // extracts the lower byte (8bits)
    uint16_t lsb_half = value & 0b11111111;
    // moving msb to the left
    uint16_t result = value >> 8;
    // adding in the lsb on the left side of result
    lsb_half = lsb_half << 8;

    return lsb_half | result;
}
