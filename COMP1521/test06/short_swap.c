// Swap bytes of a short

#include <stdint.h>
#include <stdlib.h>
#include <assert.h>

// given uint16_t value return the value with its bytes swapped
uint16_t short_swap(uint16_t value) {
    uint16_t high = value & 0xFF00;  // extract high byte
    uint16_t low  = value & 0x00FF;  // extract low byte
    return (high >> 8) | (low << 8);
}
