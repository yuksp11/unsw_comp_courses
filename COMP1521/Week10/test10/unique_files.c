#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

int main(int argc, char **argv)
{
    struct stat s;
    ino_t seen[argc]; // an array to track seen inodes
    int count = 0;

    for (int i = 1; i < argc; i++) {
        stat(argv[i], &s);

        // check to see if this inode has been seen before
        int already_seen = 0;
        for (int j = 0; j < count; j++) {
            if (seen[j] == s.st_ino) {
                already_seen = 1;
                break;
            }
        }
        // if not already seen, add it to the seen array
        if (!already_seen) {
            seen[count++] = s.st_ino;
            printf("%s\n", argv[i]);
        }
    }

    return EXIT_SUCCESS;
}
