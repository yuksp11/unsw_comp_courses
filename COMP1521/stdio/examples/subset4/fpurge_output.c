#include "../../cs1521_stdio.h"

int main(void) {
    char *hello = "hello ";
    char *world = "world!\n";

    int err = cs1521_fputs(hello, cs1521_stdout);
    if (err) {
        cs1521_printf("failed fputs()\n");
        return 1;
    }

    err = cs1521_fpurge(cs1521_stdout);
    if (err) {
        cs1521_printf("failed fpurge()\n");
        return 1;
    }

    err = cs1521_fputs(world, cs1521_stdout);
    if (err) {
        cs1521_printf("failed fputs()\n");
        return 1;
    }

    return 0;
}