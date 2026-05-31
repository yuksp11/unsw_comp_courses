// A couple things usually available from the standard library
// which we now need to define ourselves
#define NULL ((void*) 0)
typedef unsigned int size_t;

// flags for open()
#define O_RDONLY        0x00000000
#define O_WRONLY        0x00000001
#define O_RDWR          0x00000002
#define O_ACCMODE       0x00000003
#define O_TRUNC         0x00000200     /* truncate to zero length */
#define O_CREAT         0x00000040      /* create if nonexistant */

// For the defintion of these functions
// (which are written in x86 assembly),
// see nolibc.s
extern void exit(int status);
extern int open(char *pathname, int flags, int mode);
extern int close(int fd);
extern int read(int fd, char *buf, size_t count);
extern int write(int fd, char *buf, size_t count);

// (extern tells the compiler we will resolve the symbol (label) at link time)

int my_atoi(char *s) {
    int result = 0;
    while (*s >= '0' && *s <= '9') {
        result = result * 10 + (*s - '0');
        s++;
    }
    return result;
}

int my_strlen(char *s) {
    int len = 0;
    while (s[len] != '\0') {
        len++;
    }
    return len;
}

// The real start point of our program is the _start function in nolibc.s,
// which calls main after getting argc and argv from the stack.
int main(int argc, char *argv[]) {
        if (argc < 2) {
        char *msg = "Usage: ./nolibc filename byte1 byte2 ...\n";
        write(2, msg, my_strlen(msg));  // 2 is stderr
        exit(1);
    }

    // 0644 is the file permission
    int fd = open(argv[1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        char *msg = "Error: could not create file\n";
        write(2, msg, my_strlen(msg));
        exit(1);
    }

    for (int i = 2; i < argc; i++) {
        char byte = (char) my_atoi(argv[i]);
        write(fd, &byte, 1);  // write exactly 1 byte to the file
    }

    close(fd);
}

