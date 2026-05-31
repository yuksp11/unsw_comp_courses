#include "../../cs1521_stdio.h"
#include <sys/wait.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>

extern char **environ;

int main(void) {
    char *file = "bad_file";
    char *argv[] = {"bad_file", "hello", "world!", NULL};
    pid_t pid;

    /* expect fail with errno=2 (ENOENT)*/
    int err = cs1521_posix_spawnp(&pid, file, NULL, NULL, argv, environ);
    if (err) {
        cs1521_printf("posix_spawnp() failed with errno=%d\n", errno);
    } else {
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
    }

    /*
     * add current dir to path so we can find and try execute a C source file 
     * (which does not have exe permission) 
     */
    char *path = getenv("PATH");
    char *pwd = getenv("PWD");
    strcat(path, ":");
    strcat(path, pwd);
    setenv("PATH", path, 1);
    file = "cs1521_stdio.c";
    argv[0] = "cs1521_stdio.c";

    /* expect exit with status 127 */ 
    err = cs1521_posix_spawnp(&pid, file, NULL, NULL, argv, environ);
    if (err) {
        cs1521_printf("posix_spawnp() failed with errno=%d\n", errno);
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