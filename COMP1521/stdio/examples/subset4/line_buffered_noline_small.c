#include "../../cs1521_stdio.h"

int main(void) {
    int err = cs1521_fputs("hi", cs1521_stdout);
    if (err) { 
        cs1521_printf("failed fputs()\n");
        return 1;
    }

    /* the only write(): */
    err = cs1521_fflush(cs1521_stdout);
    if (err) {
        cs1521_printf("failed fflush\n");
    }
}