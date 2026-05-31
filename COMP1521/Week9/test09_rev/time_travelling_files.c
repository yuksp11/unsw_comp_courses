#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <errno.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    time_t now = time(NULL);
    for (size_t i = 0; i < (size_t)argc; i++) {
        struct stat info;
        if (stat(argv[i], &info) == -1) {
            fprintf(stderr, "%s - %s:%s():%d - stat(\"%s\") - %s\n", argv[0], __FILE__, __func__, __LINE__ - 1, argv[i], strerror(errno));
            exit(1);
        }
        if (info.st_atim.tv_sec > now || info.st_mtim.tv_sec > now) {
            // Note that we can't print the diff becase that would make testing difficult.
            printf("%s has a timestamp that is in the future\n", argv[i]);
        }

    }

}