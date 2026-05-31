#include "../../cs1521_stdio.h"
#include <errno.h>

int main(void) {
    errno = ENOENT;
    cs1521_perror("only one write syscall");

    return 0;
}