#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <sys/stat.h>

 
void find(char *path);
 
int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <directory>\n", argv[0]);
        return 1;
    }
 
    find(argv[1]);
    return 0;
}
 
void find(char *path) {
    // print current path
    printf("%s\n", path);
 
    // Open it as a directory
    DIR *dp = opendir(path);
    if (dp == NULL) {
        // Not a directory (it's a regular file)
        return;
    }

    struct dirent *entry;
    while ((entry = readdir(dp)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        // Construct full path
        char child_path[1024];
        snprintf(child_path, sizeof(child_path), "%s/%s", path, entry->d_name);
        // recurse
        find(child_path);
    }
    closedir(dp);
}