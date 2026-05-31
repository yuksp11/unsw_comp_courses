#include <assert.h>
#include <stdint.h>
#include <stdlib.h>

// given a uint32_t value,
// return 1 iff the least significant (bottom) byte
// is equal to the 2nd least significant byte; and
// return 0 otherwise
int practice_q2(uint32_t value) {
    // extract LSB
    uint32_t lsb_1 = value & 0b11111111;
    // extract second LSB
    uint32_t lsb_2 = (value >> 8) & 0b11111111;

    if (lsb_1 != lsb_2) {
        return 0;
    }
    return 1;
}
