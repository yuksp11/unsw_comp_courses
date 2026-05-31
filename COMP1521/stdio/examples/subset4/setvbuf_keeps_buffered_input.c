#include "../../cs1521_stdio.h"

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/mips.txt", "r");
    if (f == NULL) {
        cs1521_printf("failed fopen()\n");
        return 1;
    }

    int ch = cs1521_fgetc(f);
    if (ch == cs1521_EOF) {
        cs1521_printf("failed fgetc()\n");
        return 1;
    }

    char newbuf[4];
    int err = cs1521_setvbuf(f, newbuf, cs1521__IOFBF, 4);    
    if (err) {
        cs1521_printf("failed setvbuf()\n");
        return 1;
    }

    ch = cs1521_fgetc(f);
    if (ch == cs1521_EOF) {
        cs1521_printf("failed fgetc()\n");
        return 1;
    }

    err = cs1521_fclose(f);
    if (err) {
        cs1521_printf("failed fclose()\n");
        return 1;
    }

    return 0;
}