#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <sys/stat.h>

#define MAX_PATH_LEN 1024

void walktree(char *path) {
    DIR *d = opendir(path);
    if (!d) {
        return;
    }

    struct dirent *de;
    while ((de =  readdir(d))) {
        if (strcmp(de->d_name, ".") == 0 || strcmp(de->d_name, "..") == 0) {
            continue;
        }

        struct stat s;
        char fullpath[MAX_PATH_LEN];

        if (strlen(path) + strlen(de->d_name) >= MAX_PATH_LEN) {
            fprintf(stderr, "path \"%s/%s\" too long\n", path, de->d_name);
            return;
        }

        sprintf(fullpath, "%s/%s", path, de->d_name);
        puts(fullpath);
        int err = stat(fullpath, &s);
        if (err) {
            continue;
        }

        if (S_ISDIR(s.st_mode)) {
            walktree(fullpath);
        }
    }

    closedir(d);

}


int main(int argc, char **argv) {
    puts(argv[1]);
    walktree(argv[1]);
}