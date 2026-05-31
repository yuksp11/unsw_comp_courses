#include "../../cs1521_stdio.h"
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/temp.txt", "w");

    int err = cs1521_fflush(f);
    if (err) {
        cs1521_printf("failed fflush()\n");
        return 1;
    }

    err = cs1521_fclose(f);
    if (err) {
        cs1521_printf("failed fclose()\n");
        return 1;
    }

    return 0;
}