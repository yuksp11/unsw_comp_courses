#include "../../cs1521_stdio.h"
#include <errno.h>

int main(void) {
    // expect errno=84 (EILSEQ; invalid sequence)
    cs1521_wchar_t c = cs1521_fputwc(0x10FFFF + 1, cs1521_stdout);
    if (c == cs1521_WEOF) {
        cs1521_printf("fputwc failed with errno=%d\n", errno);
    } else {
        cs1521_printf("fputwc succeeded\n");
    }

    // expect errno=84 (EILSEQ; invalid sequence)
    c = cs1521_fputwc(0xd888, cs1521_stdout);
    if (c == cs1521_WEOF) {
        cs1521_printf("fputwc failed with errno=%d\n", errno);
    } else {
        cs1521_printf("fputwc succeeded\n");
    }

    return 0;
}