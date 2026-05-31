#include "../../cs1521_stdio.h"

int main(void) {
    cs1521_wchar_t err = cs1521_fputwc(0x1f480, cs1521_stdout);

    if (err != 0x1f480) {
        cs1521_printf("fputwc failed\n");
        return 1;
    }

    int close_err = cs1521_fclose(cs1521_stdout);
    if (close_err) {
        cs1521_printf("failed close()\n");
        return 1;
    }

    return 0;
}