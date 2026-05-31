// generate the encoded binary for an addi instruction, including opcode and operands

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <assert.h>

#include "addi.h"

// return the encoded binary MIPS for addi $t,$s, i
uint32_t addi(int t, int s, int i) {
    // >>> 0x8 << 26
    // 536870912
    // >>> hex(536870912)
    // '0x20000000' for the opcode

    return          0x20000000 | // opcode
           ((uint32_t)s) << 21 | // operands
           ((uint32_t)t) << 16 |
           (i & 0xFFFF); // wants the bottom 16 bits so & w 1s

}
