// generate the encoded binary for an addi instruction, including opcode and operands

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <assert.h>

#include "addi.h"

// return the encoded binary MIPS for addi $t,$s, i
uint32_t addi(int t, int s, int i) {
    uint32_t opcode = 0x8;          // 001000 
    uint32_t imm    = (uint16_t)i;  // truncate to 16 bits 

    return (opcode << 26) | (s << 21) | (t << 16) | imm;
}
