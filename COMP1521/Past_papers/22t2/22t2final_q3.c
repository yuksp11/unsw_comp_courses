#include <stdint.h>

/**
 * Return the provided value but with its bytes reversed.
 *
 * For example, 22t2final_q3(0x12345678) => 0x78563412
 *
 * *Note* that your task is to
 * reverse the order of *bytes*,
 * *not* to reverse the order of bits.
 **/

uint32_t _22t2final_q3(uint32_t value) {
    uint32_t result;
    uint32_t b1, b2, b3, b4;
    b1 = (value & 0xff) << 24;
    b2 = (value & (0xff << 8)) << 8;
    b3 = (value & (0xff << 16)) >> 8;
    b4 = (value & (0xff000000)) >> 24;

    result = b1 | b2 | b3 | b4;

    return result;
}
