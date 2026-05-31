// count bits in a uint64_t

#include <assert.h>
#include <stdint.h>
#include <stdlib.h>

// return how many 1 bits value contains
int bit_count(uint64_t value) {
    int count = 0;
    while (value) {
        count += value & 1;  // check lowest bit and add to count if 1
        value >>= 1;         // shift right
    }
    return count;
}
