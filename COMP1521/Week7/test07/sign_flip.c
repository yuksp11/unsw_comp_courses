#include "sign_flip.h"

// given the 32 bits of a float return it with its sign flipped
uint32_t sign_flip(uint32_t f) {
    // if both are 1 ^ 1 gives 0 so flips it
    return f ^ 0x80000000;
}
