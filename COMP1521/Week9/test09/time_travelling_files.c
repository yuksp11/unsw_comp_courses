#include <stdio.h>
#include <time.h>
#include <sys/stat.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {

    time_t now = time(NULL);

    for (int i = 1; i < argc; i++) {
        char* filename = argv[i];
        // stat struct holds all the metadata about the file
        struct stat file_stat;
        stat(filename, &file_stat);
        // time of last access is greater than now or time of last modification is greater than now
        if (file_stat.st_atime > now || file_stat.st_mtime > now) {
            printf("%s has a timestamp that is in the future\n", argv[i]);
        }
    }
    return 0;
}