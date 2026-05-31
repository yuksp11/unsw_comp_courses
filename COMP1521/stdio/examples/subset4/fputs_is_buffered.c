#include "../../cs1521_stdio.h"

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/temp.txt", "w");
    for (int i = 0; i < cs1521_BUFSIZ; i++) {
        int ch = cs1521_fputs("a", f);
        if (ch == cs1521_EOF) {
            cs1521_printf("failed fputc()\n");
            return 1;
        }
    }

    int err = cs1521_fclose(f);
    if (err) {
        cs1521_printf("failed fclose()\n");
        return 1;
    }

    return 0;
}

