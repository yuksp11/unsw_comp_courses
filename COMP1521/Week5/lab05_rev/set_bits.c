#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>


uint32_t set_bits(uint32_t num);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <integer>\n", argv[0]);
        return 1;
    }

    int num = strtol(argv[1], NULL, 0);
    printf("%d\n", set_bits(num));

    return 0;
}

// return num with the 4th bit set to 0 and
// the 7th bit set to 1
uint32_t set_bits(uint32_t num) {
    // (1u << 4)

    uint32_t new_num = num & ~(1u << 4);
    
    new_num = new_num | ( 1u << 7); // setting bit 7 to 1

    return new_num;
}
