#include "../../cs1521_stdio.h"

int main(void) {
    char buf[17] = {0};
    size_t nelems = cs1521_fread(buf, 1, 16, cs1521_stdin);
    
    cs1521_printf("fread(buf, 1, 16, stdin)=%d\n", nelems);
    cs1521_printf("buf=\"%s\"\n", buf);

    return 0;
}