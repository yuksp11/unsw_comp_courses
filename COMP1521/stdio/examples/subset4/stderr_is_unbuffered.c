#include "../../cs1521_stdio.h"

int main(void) {
    cs1521_fputc('a', cs1521_stderr);
    cs1521_fputc('b', cs1521_stderr);
    cs1521_fputc('c', cs1521_stderr);

    return 0;
}