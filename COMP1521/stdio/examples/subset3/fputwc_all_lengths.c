#include "../../cs1521_stdio.h"

int main(void) {
    cs1521_wchar_t c = cs1521_fputwc(0x61, cs1521_stdout);
    if (c == cs1521_WEOF) {
        cs1521_printf("failed cs1521_fputwc\n");
        return 1;
    }

    c = cs1521_fputwc(0x3b5, cs1521_stdout);
    if (c == cs1521_WEOF) {
        cs1521_printf("failed cs1521_fputwc\n");
        return 1;
    }

    c = cs1521_fputwc(0x2661, cs1521_stdout);
    if (c == cs1521_WEOF) {
        cs1521_printf("failed cs1521_fputwc\n");
        return 1;
    }

    c = cs1521_fputwc(0x1f608, cs1521_stdout);
    if (c == cs1521_WEOF) {
        cs1521_printf("failed cs1521_fputwc\n");
        return 1;
    }

    int err = cs1521_fclose(cs1521_stdout);
    if (err) {
        cs1521_printf("failed fclose()\n");
        return 1;
    }

    return 0;
}