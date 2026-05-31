#include <stdio.h>

int main(int argc, char *argv[]) {

    FILE *input = fopen(argv[1], "rb");
    FILE *temp = fopen("tempfile", "wb");

    int c;
    // reading one byte at a time
    while((c = fgetc(input)) != EOF) {
        // checking ASCII range
        if (c < 128) {
            fputc(c, temp);
        }
    }

    fclose(input);
    fclose(temp);

    remove(argv[1]);
    rename("tempfile", argv[1]);

    return 0;
}