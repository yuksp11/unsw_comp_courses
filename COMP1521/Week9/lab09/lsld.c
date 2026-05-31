#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>

void print_permissions(mode_t mode) {
    // File type character: index into "?pc?d?b?-?l?s" by top 4 bits
    const char *file_type = "?pc?d?b?-?l?s";
    printf("%c", file_type[(mode & S_IFMT) >> 12]);

    // Permission bits: use 3-bit index into lookup table for each group
    const char *rwx[] = {"---","--x","-w-","-wx","r--","r-x","rw-","rwx"};
    printf("%s%s%s", rwx[(mode >> 6) & 7], rwx[(mode >> 3) & 7], rwx[mode & 7]);
}

int main(int argc, char *argv[]) {
    for (int i = 1; i < argc; i++) {
        struct stat st;
        if (stat(argv[i], &st) != 0) {
            perror(argv[i]);
            continue;
        }

        // Permissions
        print_permissions(st.st_mode);

        // nlink
        printf(" %ld", (long)st.st_nlink);

        // Owner name
        struct passwd pw, *pw_res;
        char pw_buf[1024];
        getpwuid_r(st.st_uid, &pw, pw_buf, sizeof(pw_buf), &pw_res);
        printf(" %s", pw_res ? pw_res->pw_name : "?");

        // Group name
        struct group gr, *gr_res;
        char gr_buf[1024];
        getgrgid_r(st.st_gid, &gr, gr_buf, sizeof(gr_buf), &gr_res);
        printf(" %s", gr_res ? gr_res->gr_name : "?");

        // Size
        printf(" %ld", (long)st.st_size);

        // Date: recent = "Mon DD HH:MM", old = "Mon DD  YYYY"
        struct tm tm_info;
        localtime_r(&st.st_mtime, &tm_info);
        double age = difftime(time(NULL), st.st_mtime);
        char date_str[32];
        if (age >= 0 && age < 60.0 * 60.0 * 24.0 * 182.5) {
            strftime(date_str, sizeof(date_str), "%b %e %H:%M", &tm_info);
        } else {
            strftime(date_str, sizeof(date_str), "%b %e  %Y", &tm_info);
        }
        printf(" %s %s\n", date_str, argv[i]);
    }
    return 0;
}