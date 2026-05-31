#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        fprintf(stderr, "Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    char buffer[4];       // stores up to 4 printable chars
    int buf_len = 0;      // how many printable chars are in the buffer
    int printing = 0;     // printing flag

    int c;
    while ((c = fgetc(file)) != EOF) {
        if (isprint(c)) {
            if (printing) {
                // already printing a sequence, just print the char
                putchar(c);
            } else if (buf_len < 4) {
                // buffer not full yet, add to buffer
                buffer[buf_len] = c;
                buf_len++;
                if (buf_len == 4) {
                    // buffer just hit 4, print all 4 buffered chars
                    for (int i = 0; i < 4; i++) {
                        putchar(buffer[i]);
                    }
                    printing = 1;
                }
            }
        } else {
            // non-printable char
            if (printing) {
                // end of a sequence, print newline
                putchar('\n');
            }
            // reset
            buf_len = 0;
            printing = 0;
        }
    }

    // if file ends while printing
    if (printing) {
        putchar('\n');
    }

    fclose(file);
    return 0;
}