// swap pairs of bits of a 64-bit value, using bitwise operators

#include <assert.h>
#include <stdint.h>
#include <stdlib.h>

// return value with pairs of bits swapped
uint64_t bit_swap(uint64_t value) {
    uint64_t odds  = value & 0xAAAAAAAAAAAAAAAA;  // extract odd  bits (1,3,5..)
    uint64_t evens = value & 0x5555555555555555;  // extract even bits (0,2,4..)
    return (odds >> 1) | (evens << 1); // keeps the 1s
}
