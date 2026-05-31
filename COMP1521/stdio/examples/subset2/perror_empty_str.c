#include "../../cs1521_stdio.h"
#include <errno.h>

int main(void) {
    errno = EMFILE;
    cs1521_perror("");

    return 0;
}