#include "../../cs1521_stdio.h"

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/temp.txt", "w");
    for (int i = 0; i < cs1521_BUFSIZ; i++) {
        size_t err = cs1521_fwrite("a", 1, 1, f);
        if (err == 0) {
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

