#include "../../cs1521_stdio.h"
#include <errno.h>

int main(void) {
    /* expect failure with errno=2 (ENOENT no such file or directory)*/
    cs1521_FILE *f = cs1521_fopen("nonexistent", "r");
    if (f != NULL) {
        cs1521_printf("fopen succeeded\n");
    } else {
        cs1521_printf("fopen failed with errno=%d\n", errno);
    }

    /* expect failure with errno=22 (EINVAL, as per the spec)*/
    f = cs1521_fopen("examples/data/mips.txt", "asdf");
    if (f != NULL) {
        cs1521_printf("fopen succeeded\n");
    } else {
        cs1521_printf("fopen failed with errno=%d\n", errno);
    }
}