// COMP1521 22T3 ... final exam, question 4

#include <stdint.h>

int _22t3final_q4(uint32_t x) {
    int longest = 0;
    int current = 0; // checks for streak
    for (int i = 0; i < 32; i++) {
        // if bit is != 0, aka 1
        if ((x >> i) & (1u)) {
            current++;
            if (current > longest) {
                longest = current;
            }
        } else {
            current = 0;
        }
    }
    
    return longest;
}
