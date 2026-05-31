#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    char *filename1 = argv[1];
    FILE *file1 = fopen(filename1, "rb");
    char *filename2 = argv[3];
    FILE *file2 = fopen(filename2, "rb");

    long pos1 = atol(argv[2]);
    long pos2 = atol(argv[4]);

    // if fseek success == 0
    fseek(file1, pos1, SEEK_SET);
    int byte1 = fgetc(file1);
    
    fseek(file2, pos2, SEEK_SET);
    int byte2 = fgetc(file2);
    
    fclose(file1);
    fclose(file2);

    if (byte1 == EOF || byte2 == EOF || byte1 != byte2) {
        printf("byte %ld in %s and byte %ld in %s are not the same\n",
               pos1, filename1, pos2, filename2);
    } else {
        printf("byte %ld in %s and byte %ld in %s are the same\n",
               pos1, filename1, pos2, filename2);
    }

    return 0;
}