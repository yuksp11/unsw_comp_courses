#include "../../cs1521_stdio.h"
#include <unistd.h>

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/mips.txt", "r");
    if (f == NULL) {
        cs1521_printf("failed fopen(\"examples/data/mips.txt\", \"r\")\n");
        return 1;
    }

    int seek_err = cs1521_fseek(f, 15, SEEK_CUR);
    if (seek_err == -1) {
        cs1521_printf("failed fseek(f, 15, SEEK_CUR)\n");
        return 1;
    } else {
        cs1521_printf("fseek(f, 15, SEEK_CUR) returned %d\n", seek_err);
    }


    seek_err = cs1521_fseek(f, -5, SEEK_CUR);
    if (seek_err == -1) {
        cs1521_printf("failed fseek(f, -5, SEEK_CUR)\n");
        return 1;
    } else {
        cs1521_printf("fseek(f, -5, SEEK_CUR) returned %d\n", seek_err);
    }



    int ch = cs1521_fgetc(f);
    if (ch == cs1521_EOF) {
        cs1521_printf("failed fgetc(f)\n");
        return 1;
    } else {
        cs1521_printf("fgetc(f)='%c'\n", ch);
    }

    int err = cs1521_fclose(f);
    if (err) {
        cs1521_printf("failed fclose(f)\n");
        return 1;
    }

    return 0;
}