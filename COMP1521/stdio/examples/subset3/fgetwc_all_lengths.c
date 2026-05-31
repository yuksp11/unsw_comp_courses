#include "../../cs1521_stdio.h"

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/emojis.txt", "r");
    if (f == NULL) {
        cs1521_printf("failed fopen()\n");
        return 1;
    }

    cs1521_wchar_t c = cs1521_fgetwc(f);
    cs1521_printf("fgetwc(f)=0x%x\n", c);

    c = cs1521_fgetwc(f);
    cs1521_printf("fgetwc(f)=0x%x\n", c);

    c = cs1521_fgetwc(f);
    cs1521_printf("fgetwc(f)=0x%x\n", c);

    c = cs1521_fgetwc(f);
    cs1521_printf("fgetwc(f)=0x%x\n", c);

    int err = cs1521_fclose(f);
    if (err) {
        cs1521_printf("failed fclose()\n");
        return 1;
    }

    return 0;
}