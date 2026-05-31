#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <entry>\n", argv[0]);
        return 1;
    }

    // Retrieve value of the HOME environment variable
    char *home_env= getenv("HOME");
    if (home_env == NULL) {
        fprintf(stderr, "Error: HOME environment variable not set.\n");
        return 1;
    }

    // Construct the path: HOME + "/.diary"
    char path[strlen(home_env) + strlen("/.diary") + 1];
    snprintf(path, sizeof(path), "%s/.diary", home_env);

    // Open the diary file in append mode
    FILE *fp = fopen(path, "a");
    if (fp == NULL) {
        perror(path);
        return 1;
    }

    // Write all arguments separated by spaces, followed by a newline
    for (int i = 1; i < argc; i++) {
        if (i > 1) {
            fprintf(fp, " ");
        }
        fprintf(fp, "%s", argv[i]);
    }
    fprintf(fp, "\n");
 
    fclose(fp);
    return 0;

}