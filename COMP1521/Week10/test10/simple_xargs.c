#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <spawn.h>
#include <sys/wait.h>

extern char **environ;

int main(int argc, char **argv) {

    char line[1024];

    while (fgets(line, sizeof(line), stdin) != NULL) {
        // Strip the newline
        line[strcspn(line, "\n")] = '\0';
        
        // Build args: { command, line, NULL }
        char *args[] = { argv[1], line, NULL };
        
        pid_t pid;
        posix_spawn(&pid, argv[1], NULL, NULL, args, environ);
        
        // Wait for the command to finish before reading next line
        waitpid(pid, NULL, 0);
    }
    return EXIT_SUCCESS;
}