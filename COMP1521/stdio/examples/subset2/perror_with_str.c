#include "../../cs1521_stdio.h"
#include <errno.h>

int main(void) {
    errno = ENOENT;
    cs1521_perror("i love mips");

    return 0;
}