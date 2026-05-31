#include <stdio.h>
#include <stdint.h>

int main(void) {
    uint8_t b;
    uint32_t u;

    u = 0x03040506;
    // load first byte of u
    uint8_t *p = (uint8_t *) &u;

    b = *p;
    
    // prints 6 if little-endian
    // and 3 if big-endian
    printf("%x\n", b);
    return 0;
}