#include "sign_flip.h"

// given the 32 bits of a float return it with its sign flipped
uint32_t sign_flip(uint32_t f) {
    // XOR the bit u want flipped
    uint32_t result = f ^ (0b10000000000000000000000000000000);
    return result;
}
// 0b10000000000000000000000000000000