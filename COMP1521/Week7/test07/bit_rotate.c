#include "bit_rotate.h"

// return the value bits rotated left n_rotations
uint16_t bit_rotate(int n_rotations, uint16_t bits) {
    n_rotations = ((n_rotations % 16) + 16) % 16;  // normalize to [0, 15]
    return (bits << n_rotations) | (bits >> (16 - n_rotations));
}
