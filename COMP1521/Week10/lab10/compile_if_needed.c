// compile .c files specified as command line arguments
//
// if my_program.c and other_program.c is speicified as an argument then the follow two command will be executed:
// /usr/local/bin/dcc my_program.c -o my_program
// /usr/local/bin/dcc other_program.c -o other_program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <spawn.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <limits.h>   

#define DCC_PATH "/usr/local/bin/dcc"

extern char **environ;

int main(int argc, char **argv)
{
    for (int i = 1; i < argc; i++) {
        // Strip the .c extension to get the output name
        char output[PATH_MAX];
        strncpy(output, argv[i], PATH_MAX);
        char *dot = strstr(output, ".c");
        if (dot != NULL) {
            *dot = '\0';
        }

        // Check if compilation is needed
        struct stat c_stat, bin_stat;
        int needs_compile = 1;  // assume we need to compile

        if (stat(argv[i], &c_stat) != 0) {
            perror(argv[i]);
            return EXIT_FAILURE;
        }

        // If binary exists and is newer than the .c file, skip
        if (stat(output, &bin_stat) == 0) {
            if (bin_stat.st_mtime >= c_stat.st_mtime) {
                needs_compile = 0;
            }
        }

        if (!needs_compile) {
            printf("%s does not need compiling\n", argv[i]);
            continue;
        }

        // Build the args: dcc <file.c> -o <output>
        char *args[] = {DCC_PATH, argv[i], "-o", output, NULL};

        printf("running the command: \"%s %s -o %s\"\n", DCC_PATH, argv[i], output);

        pid_t pid;
        if (posix_spawn(&pid, DCC_PATH, NULL, NULL, args, environ) != 0) {
            perror("posix_spawn");
            return EXIT_FAILURE;
        }

        // Wait for the child to finish before spawning the next one
        int status;
        if (waitpid(pid, &status, 0) == -1) {
            perror("waitpid");
            return EXIT_FAILURE;
        }
    }

    return EXIT_SUCCESS;
}
