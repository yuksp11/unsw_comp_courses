#include "../../cs1521_stdio.h"
#include <errno.h>

int main(void) {
    errno = ESPIPE;
    cs1521_perror(NULL);

    return 0;
}