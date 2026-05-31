#include "../../cs1521_stdio.h"
#include <errno.h>

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/utf_early_eof.txt", "r");
    if (f == NULL) {
        cs1521_printf("failed fopen()\n");
        return 1;
    }

    // expect errno=84 (EILSEQ; invalid sequence)
    cs1521_wchar_t c = cs1521_fgetwc(f);
    if (c == cs1521_WEOF) {
        cs1521_printf("fgetwc failed with errno=%d\n", errno);
    } else {
        cs1521_printf("fgetwc succeeded\n");
    }

    int err = cs1521_fclose(f);
    if (err) {
        cs1521_printf("failed fclose\n");
        return 1;
    }

    f = cs1521_fopen("examples/data/utf_bad_header.txt", "r");
    if (f == NULL) {
        cs1521_printf("failed fopen()\n");
        return 1;
    }

    // expect errno=84 (EILSEQ; invalid sequence)
    c = cs1521_fgetwc(f);
    if (c == cs1521_WEOF) {
        cs1521_printf("fgetwc failed with errno=%d\n", errno);
    } else {
        cs1521_printf("fgetwc succeeded\n");
    }

    err = cs1521_fclose(f);
    if (err) {
        cs1521_printf("failed fclose\n");
        return 1;
    }

    return 0;
}