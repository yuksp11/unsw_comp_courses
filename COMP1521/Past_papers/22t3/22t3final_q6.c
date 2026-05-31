// COMP1521 22T3 ... final exam, question 6

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

int main(int argc, char *argv[]) {

    assert(argc == 3);

    char *filename = argv[1];
    int line = atoi(argv[2]);

    assert(line > 0);

    FILE *stream = fopen(filename, "r");
    FILE *temp = fopen("temp_file", "w");

    // char c[1024];
    // int i = 1;
    // while ((fgets(c, sizeof(c), stream)) != NULL) {
    //     if (i != line) {
    //         fputs(c, temp);
    //     }
    //     i++;
    // }
    // another way using fgetc

    int c;
    int i = 1;
    while ((c = fgetc(stream)) != EOF) {
        if (i != line) {
            fputc(c, temp);
        }
        // if there is a new line increase the line counter
        if (c == '\n') {
            i++;
        }
    }


    fclose(stream);
    fclose(temp);
    rename("temp_file", filename);
    return 0;
}
