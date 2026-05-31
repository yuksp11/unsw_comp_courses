#include "../../cs1521_stdio.h"

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/big.txt", "r");
    if (f == NULL) {
        cs1521_printf("failed fopen()\n");
    }

    /* one read() */
    char buf[5] = {0};
    char *err = cs1521_fgets(buf, 5, f);
    if (err == NULL) {
        cs1521_printf("failed fgets()\n");
        return 1;
    }

    /* this will require ten more reads() */
    char buf2[41000];
    size_t nbytes = cs1521_fread(buf2, 1, 41000, f);
    if (nbytes < 41000) {
        cs1521_printf("failed fread() (return=%d)\n", nbytes);
        return 1;
    }

    int close_err = cs1521_fclose(f);
    if (close_err) {
        cs1521_printf("failed fclose()\n");
        return 1;
    }

    return 0;
}