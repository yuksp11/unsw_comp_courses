#include "../../cs1521_stdio.h"
#include <sys/wait.h>

extern char **environ;

int main(void) {
    char *file = "cat";
    char *argv[] = {"cat", "examples/subset3/posix_spawnp_cat.c", NULL};
    pid_t pid;

    int err = cs1521_posix_spawnp(&pid, file, NULL, NULL, argv, environ);
    if (err) {
        cs1521_printf("posix_spawnp() failed\n");
        return 1;
    }

    int wstatus;
    err = waitpid(pid, &wstatus, 0);
    if (err == -1) {
        cs1521_printf("waitpid() failed\n");
        return 1;
    }

    if (WIFEXITED(wstatus)) {
        cs1521_printf("subprocess terminated with status %d\n", WEXITSTATUS(wstatus));
    } else {
        cs1521_printf("subprocess did not exit normally\n");
    }

    return 0;
}
