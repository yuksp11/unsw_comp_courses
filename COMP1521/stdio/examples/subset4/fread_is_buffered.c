#include "../../cs1521_stdio.h"

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/numbers.txt", "r");
    char buf[cs1521_BUFSIZ];

    for (int i = 0; i < cs1521_BUFSIZ; i++) {
        size_t bytes_read = cs1521_fread(&buf[i], 1, 1, f);
        if (bytes_read == 0) {
            cs1521_printf("failed fread()\n");
            return 1;
        }
    }

    for (int i = 0; i < cs1521_BUFSIZ; i++) {
        if (buf[i] != (((i + 1) % 10) + '0')) {
            cs1521_printf("buf[i]=%c (but expected %c)\n", buf[i], (((i + 1) % 10) + '0'));
            return 1;
        }
    }

    int err = cs1521_fclose(f);
    if (err) {
        cs1521_printf("failed fclose(f)\n");
        return 1;
    }

    return 0;
}

