#include "../../cs1521_stdio.h"

int main(void) {
    int err = cs1521_fputs("hi\n", cs1521_stdout);
    if (err) { 
        cs1521_printf("failed fputs()\n");
        return 1;
    }

    /* should be 1x syscall already, no need to flush */
}