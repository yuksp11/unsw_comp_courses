// count bits in a uint64_t

#include <assert.h>
#include <stdint.h>
#include <stdlib.h>

// // return how many 1 bits value contains
// int bit_count(uint64_t value) {
//     int result = 0;

//     for (int i = 0; i < 64; i++) {
//         // checking if non-zero then add to counter
//         if (value & (1ULL << i)) {
//             result++;
//         }
//     }

//     return result;
// }

// return how many 1 bits value contains
int bit_count(uint64_t value) {
    int result = 0;

    for (int i = 0; i < 64; i++) {
        // checking if non-zero then add to counter
        if ((value >> i) & 1) {
            result++;
        }
    }

    return result;
}

