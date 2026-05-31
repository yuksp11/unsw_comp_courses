#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <sys/dir.h>
#include <sys/stat.h>
#include <sys/types.h>

void create_archive_recurse(FILE *out_file, char *dirname);

void write_archive_line(FILE *out_file, char *pathname) {
    fprintf(out_file, "%zu ", strlen(pathname));

    for (char *s = pathname; *s; s++) {
        fprintf(out_file, "%02x", *s);
    }
    struct stat statbuf;
    if (stat(pathname, &statbuf)) {
        perror(pathname);
        exit(1);
    }

    if (S_ISREG(statbuf.st_mode)) {
        fprintf(out_file, " f ");

        FILE *this_file = fopen(pathname, "r");
        if (!this_file) {
            perror(pathname);
            exit(1);
        }

        int byte;
        while ((byte = fgetc(this_file)) != EOF) {
            fprintf(out_file, "%02x", byte);
        }

        if (fclose(this_file)) {
            perror(pathname);
            exit(1);
        }

        fprintf(out_file, "!\n");
    } else if (S_ISDIR(statbuf.st_mode)) {
        fprintf(out_file, " d\n");
        create_archive_recurse(out_file, pathname);
    } else {
        assert(0);
    }
}

void create_archive_recurse(FILE *out_file, char *dirname) {
    DIR *dirp = opendir(dirname);
    if (!dirp) {
        perror(dirname);
        exit(1);
    }

    struct dirent *dirent;
    while ((dirent = readdir(dirp)) != NULL) {
        if (!strcmp(dirent->d_name, ".") || !strcmp(dirent->d_name, "..")) {
            continue;
        }

        size_t pathname_len = strlen(dirname) + strlen(dirent->d_name) + 2;
        char *pathname = malloc(pathname_len);
        if (!pathname) {
            perror("malloc");
            exit(1);
        }

        snprintf(pathname, pathname_len, "%s/%s", dirname, dirent->d_name);

        write_archive_line(out_file, pathname);

        free(pathname);
    }

    if (closedir(dirp)) {
        perror(dirname);
        exit(1);
    }
}

void create_archive(char *out_pathname, char *dirname) {
    FILE *fp = fopen(out_pathname, "w");
    if (!fp) {
        perror(out_pathname);
        exit(1);
    }

    write_archive_line(fp, dirname);

    fclose(fp);
}

void extract_archive(char *archive_name) {
    FILE *archive = fopen(archive_name, "r");
    if (!archive) {
        perror(archive_name);
        exit(1);
    }

    size_t pathname_len;
    while (fscanf(archive, "%zu", &pathname_len) == 1) {
        char *pathname = malloc(pathname_len + 1);
        if (!pathname) {
            perror("malloc");
            exit(1);
        }

        for (int i = 0; i < pathname_len; i++) {
            unsigned byte;
            assert(fscanf(archive, "%2x", &byte) == 1);
            pathname[i] = byte;
        }

        pathname[pathname_len] = 0;

        char filetype;
        assert(fscanf(archive, " %c", &filetype) == 1);

        if (filetype == 'f') {
            FILE *writer = fopen(pathname, "w");
            if (!writer) {
                perror(pathname);
                exit(1);
            }

            int byte;
            while (fscanf(archive, "%2x", &byte) == 1) {
                fputc(byte, writer);
            }

            if (fclose(writer)) {
                perror(pathname);
                exit(1);
            }

            char terminator;
            assert(fscanf(archive, "%c", &terminator));
            assert(terminator == '!');
        } else if (filetype == 'd') {
            if (mkdir(pathname, 0777)) {
                perror(pathname);
                exit(1);
            }
        } else {
            assert(0);
        }

        free(pathname);
    }

    if (fclose(archive)) {
        perror(archive_name);
        exit(1);
    }
}

int main(int argc, char *argv[]) {
    if (argc == 3) {
        create_archive(argv[1], argv[2]);
    } else {
        extract_archive(argv[1]);
    }
}