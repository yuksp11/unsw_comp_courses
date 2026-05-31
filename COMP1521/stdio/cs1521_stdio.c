// COMP1521 Assignment 2: stdio
//
// Name: Yuktha Pathi [z5324137]
// Date: [12/04/2026]
//

#include "cs1521_stdio.h"

#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stdbool.h>
#include <sys/stat.h>
#include <string.h>

struct file {
    int file_descriptor;
    int eof;    // 1 if EOF has been reached, 0 otherwise
    int error;    // 1 if an error has occurred, 0 otherwise
};

struct file stdin_file = {
    .file_descriptor = 0,
    .eof = 0,
    .error = 0
};

struct file stout_file = {
    .file_descriptor = 1,
    .eof = 0,
    .error = 0
};

struct file stderr_file = {
    .file_descriptor = 2,
    .eof = 0,
    .error = 0
};

cs1521_FILE *cs1521_stdin = &stdin_file;
cs1521_FILE *cs1521_stdout = &stout_file;
cs1521_FILE *cs1521_stderr = &stderr_file;

////////////////////////////////
// HELPER FUNCTION PROTOTYPES //
////////////////////////////////


//////////////
// SUBSET 0 //
//////////////

cs1521_FILE *cs1521_fopen(char *pathname, char *mode) {
    int flags;

    // fopen() modes to corresponding flags
    if (strcmp(mode, "r") == 0) {
        flags = O_RDONLY;                       
    } else if (strcmp(mode, "w") == 0) {
        flags = O_WRONLY | O_CREAT | O_TRUNC;   
    } else if (strcmp(mode, "a") == 0) {
        flags = O_WRONLY | O_CREAT | O_APPEND;  
    } else if (strcmp(mode, "r+") == 0) {
        flags = O_RDWR;                        
    } else if (strcmp(mode, "w+") == 0) {
        flags = O_RDWR | O_CREAT | O_TRUNC;    
    } else if (strcmp(mode, "a+") == 0) {
        flags = O_RDWR | O_CREAT | O_APPEND;    
    } else {
        // provided mode is not one of the six strings
        errno = EINVAL;  
        return NULL;     
    }

    int fd;
    if (flags & O_CREAT) {
        // O_CREAT requires a third argument
        // permissions for the new file
        fd = open(pathname, flags, 0644);
    } else {
        fd = open(pathname, flags);
    }

    // open() failed
    if (fd == -1) {
        return NULL;
    }

    // allocate memory for file struct using malloc
    cs1521_FILE *stream = malloc(sizeof(cs1521_FILE));

    if (stream == NULL) {
        close(fd);   
        return NULL;
    }
    
    // store the file descriptor inside the cs1521_FILE
    stream->file_descriptor = fd;
    stream->eof = 0;
    stream->error = 0;

    // for append modes, position offset at end of file immediately
    if (flags & O_APPEND) {
        lseek(fd, 0, SEEK_END);
    }

    // return the pointer to the cs1521_FILE
    return stream;
}

int cs1521_fclose(cs1521_FILE *stream) {
    int flag;
    // close the underlying file descriptor referred to by stream
    flag = close(stream->file_descriptor);
    // free malloc memory if not stdin, stdout and stderr
    if (stream != cs1521_stdin && 
        stream != cs1521_stdout && 
        stream != cs1521_stderr) {
        free(stream);
    }
    
    // close failed
    if (flag == -1) {
        return -1;
    }

    // success
    return 0;
}

int cs1521_fileno(cs1521_FILE *stream) {
    return stream->file_descriptor;
}

int cs1521_fgetc(cs1521_FILE *stream) {
    // if eof already set, don't even try to read
    if (stream->eof == 1) {
        return cs1521_EOF;
    }

    unsigned char byte;
    // read(fd, byte, size of byte to read);
    int flag = read(stream->file_descriptor, &byte, 1);

    // eof == 0, error == -1
    if (flag == 0) {
        stream->eof = 1;    
        return cs1521_EOF;
    } else if (flag == -1) {
        stream->error = 1; 
        return cs1521_EOF;
    } 

    // return the byte on success
    return byte;
}

int cs1521_fputc(int c, cs1521_FILE *stream) {
    // extract the least significant byte from c
    unsigned char byte = c & 0xFF;
    // read(fd, byte, size of byte to read);
    int flag = write(stream->file_descriptor, &byte, 1);

    // error code is -1
    if (flag == -1) {
        stream->error = 1; 
        return cs1521_EOF;
    }   

    // return the byte on success
    return byte;
}

//////////////
// SUBSET 1 //
//////////////

size_t cs1521_fread(void *ptr, size_t size, size_t nitems, cs1521_FILE *stream) {
    // if eof already set, don't even try to read
    if (stream->eof == 1) {
        return 0;
    }

    size_t total_bytes = size * nitems;
    size_t bytes_read = 0;

    // reading till end
    while (bytes_read < total_bytes) {
        // start reading from just after how many bytes have been read
        int result = read(stream->file_descriptor, ptr + bytes_read, total_bytes - bytes_read);
        
        // error
        if (result == -1) {
            stream->error = 1; 
            return 0;
        } // EOF
        else if (result == 0) {
            stream->eof = 1; 
            break;
        }

        bytes_read += result;
    }
    // return number of items
    return bytes_read / size;
}

size_t cs1521_fwrite(void *ptr, size_t size, size_t nitems, cs1521_FILE *stream) {
    size_t total_bytes = size * nitems;

    int result = write(stream->file_descriptor, ptr, total_bytes);
    
    // error
    if (result == -1) {
        stream->error = 1; 
        return 0;
    } 

    // return number of items
    return result / size;
}

char *cs1521_fgets(char *ptr, size_t size, cs1521_FILE *stream) {

    if (size == 0) {
        errno = EINVAL;  
        stream->error = 1; 
        return NULL; 
    } 

    // if eof already set, don't even try to read
    if (stream->eof == 1) {
        return NULL;
    }

    size_t bytes_read = 0;

    // while fgets doesn't encounter a newline byte '\n' and EOF keep reading
    while (bytes_read < size - 1) {
        unsigned char byte;
        // read one byte at a time
        int result = read(stream->file_descriptor, &byte, 1);

        // error
        if (result == -1) {
            stream->error = 1; 
            return NULL;
        } else if (result == 0) {
            // EOF
            stream->eof = 1; 
            break;
        }
        
        // store the byte into the buffer
        ptr[bytes_read] = byte;
        bytes_read++;

        // stop after newline
        if (byte == '\n') {
            break;
        }
    }

    // if no bytes read at all, return NULL
    if (bytes_read == 0) {
        return NULL;
    }

    // add null terminator after last byte
    ptr[bytes_read] = '\0';

    return ptr;
}

int cs1521_fputs(char *s, cs1521_FILE *stream) {
    // total number of bytes to write
    size_t len = strlen(s);

    int result = write(stream->file_descriptor, s, len);
    
    // error or partially succeeds
    if (result == -1 || (size_t)result != len) {
        stream->error = 1; 
        return cs1521_EOF;
    } 

    return 0;
}


//////////////
// SUBSET 2 //
//////////////

int cs1521_fseek(cs1521_FILE *stream, long offset, int whence) {
    // Check if whence is valid
    if (whence != SEEK_SET && whence != SEEK_CUR && whence != SEEK_END) {
        errno = EINVAL;
        return -1;
    }
    // Checking if stream is a pipe, fifo or socket
    struct stat stream_stat;
    if (fstat(stream->file_descriptor, &stream_stat) == -1) {
        return -1;
    }
    if (S_ISFIFO(stream_stat.st_mode) || S_ISSOCK(stream_stat.st_mode)) {
        errno = ESPIPE;
        return -1;
    }

    // Call lseek
    long result = lseek(stream->file_descriptor, offset, whence);
    // lseek failed
    if (result == -1) {
        return -1;
    }

    // success
    stream->eof = 0;
    return 0;
}

long cs1521_ftell(cs1521_FILE *stream) {
    // lseek called with 0 offset and results the current pos
    long result = lseek(stream->file_descriptor, 0, SEEK_CUR);

    // lseek failed
    if (result == -1) {
        return -1;
    }

    return result;
}

void cs1521_perror(char *msg) {
    // strerror() gets the system error message for current errno
    char *error = strerror(errno);

    // build the output string in a buffer
    char buffer[1024];
    buffer[0] = '\0'; 

    // if msg is NULL or empty, just print the error message
    if (msg == NULL || msg[0] == '\0') {
        strcat(buffer, error);
    } else {
        // msg + ": " + error
        strcat(buffer, msg);
        strcat(buffer, ": ");
        strcat(buffer, error);
    }
    
    strcat(buffer, "\n");

    // write to stderr with one write call via fputs
    cs1521_fputs(buffer, cs1521_stderr);
}

int cs1521_feof(cs1521_FILE *stream) {
    return stream->eof;
}

int cs1521_ferror(cs1521_FILE *stream) {
    return stream->error; 
}

void cs1521_clearerr(cs1521_FILE *stream) {
    // clear eof and error flags
    stream->eof = 0;
    stream->error = 0;
}

//////////////
// SUBSET 3 //
//////////////

cs1521_wchar_t cs1521_fgetwc(cs1521_FILE *stream) {
    // check for eof 
    if (stream->eof == 1) {
        return cs1521_WEOF;
    }
    // reading first byte to check how many bytes the codepoint uses
    unsigned char first_byte;
    int result = read(stream->file_descriptor, &first_byte, 1);

    // error
    if (result == -1) {
        stream->error = 1; 
        return cs1521_WEOF;
    } else if (result == 0) {
        // EOF
        stream->eof = 1; 
        return cs1521_WEOF;
    }

    // checking how many bytes the codepoint uses and extract relevant bits
    int num_bytes;
    cs1521_wchar_t codepoint;

    // if statement checking if its a 1 byte char
    if ((first_byte & 0b10000000) == 0b00000000) {
        num_bytes = 1;
        // extracting the last 7 bits
        codepoint = first_byte & 0b01111111;
    } else if ((first_byte & 0b11100000) == 0b11000000) {
        num_bytes = 2;
        codepoint = first_byte & 0b00011111;
    } else if ((first_byte & 0b11110000) == 0b11100000) {
        num_bytes = 3;
        codepoint = first_byte & 0b00001111;
    } else if  ((first_byte & 0b11111000) == 0b11110000) {
        num_bytes = 4;
        codepoint = first_byte & 0b00000111;
    } else {
        // invalid first byte
        errno = EILSEQ;
        stream->error = 1;
        return cs1521_WEOF;
    }

    // read the remaining continuation bytes
    for (int i = 1; i < num_bytes; i++) {
        unsigned char cont_byte;
        result = read(stream->file_descriptor, &cont_byte, 1);

        if (result == 0) {
            // EOF in middle of codepoint -> incomplete encoding
            stream->eof = 1;
            errno = EILSEQ;
            return cs1521_WEOF;
        } else if (result == -1) {
            stream->error = 1;
            return cs1521_WEOF;
        }

        // continuation bytes must start with 10xxxxxx
        if ((cont_byte & 0b11000000) != 0b10000000) {
            errno = EILSEQ;
            stream->error = 1;
            return cs1521_WEOF;
        }

        // shift existing bits left 6, add the 6 new bits
        codepoint = (codepoint << 6) | (cont_byte & 0b00111111);
    }

    return codepoint;
}

cs1521_wchar_t cs1521_fputwc(cs1521_wchar_t wc, cs1521_FILE *stream) {
    // check if wc is a valid UTF-32 codepoint
    if (wc > 0x10FFFF || (wc >= 0xD800 && wc <= 0xDFFF)) {
        errno = EILSEQ;
        return cs1521_WEOF;
    }
    // find out how many bytes are needed to build the UTF-8 bytes
    unsigned char bytes[4];
    int num_bytes;

    if (wc <= 0b1111111) {
        // 1 byte -> 7 bits checking
        num_bytes = 1;
        // extracting the last bits
        // 1 byte: 0xxxxxxx
        bytes[0] = wc & 0b01111111;
    } else if (wc <= 0b11111111111) {
        // 2 bytes -> 11 bits checking
        num_bytes = 2;
        // 2 bytes: 110xxxxx 10xxxxxx
        // shift by 6 because we want the top 5 bits
        // 11 - 5 = 6
        bytes[0] = 0b11000000 | (wc >> 6);
        bytes[1] = 0b10000000 | (wc & 0b00111111);
    } else if (wc <= 0b1111111111111111) {
        num_bytes = 3;
        // 3 bytes: 1110xxxx 10xxxxxx 10xxxxxx
        // 16 - 4 = 12
        bytes[0] = 0b11100000 | (wc >> 12);
        bytes[1] = 0b10000000 | ((wc >> 6) & 0b00111111);
        bytes[2] = 0b10000000 | (wc & 0b00111111);
    }  else {
        num_bytes = 4;
        // 4 bytes: 11110xxx 10xxxxxx 10xxxxxx 10xxxxxx
        // 21 - 3 = 18
        bytes[0] = 0b11110000 | (wc >> 18);
        bytes[1] = 0b10000000 | ((wc >> 12) & 0b00111111);
        bytes[2] = 0b10000000 | ((wc >> 6)  & 0b00111111);
        bytes[3] = 0b10000000 | (wc & 0b00111111);
    }

    // writing all the bytes
    int result = write(stream->file_descriptor, bytes, num_bytes);

    // error or partial write
    if (result == -1 || result != num_bytes) {
        stream->error = 1;
        return cs1521_WEOF;
    }

    // success
    return wc;
}

int cs1521_posix_spawnp(pid_t *pid, char *file, 
                       cs1521_posix_spawn_file_actions_t *file_actions,
                       cs1521_posix_spawnattr_t * attrp, char *argv[], char *envp[]) {
    (void) file_actions;
    (void) attrp;

    // get PATH environ variable
    char *path = getenv("PATH");
    if (path == NULL) {
        errno = ENONET;
        return -1;
    }

    // searching directories in PATH for target file
    char full_path[1024];
    char path_copy[1024];
    // copy path so can be modified it with strtok
    strncpy(path_copy, path, 1024);

    // strtok splits the string by ':' each call returns next directory
    char *dir = strtok(path_copy, ":");

    while (dir != NULL) {
        // build the full path: directory + "/" + file
        strcpy(full_path, dir);
        strcat(full_path, "/");
        strcat(full_path, file);

        // check if file exists and is executable using stat
        struct stat file_stat;
        if (stat(full_path, &file_stat) == 0) {
            // check if it is a regular file
            if (S_ISREG(file_stat.st_mode)) {
                // found it so stop searching
                break;
            }
        }

        // not found in this directory, try next
        full_path[0] = '\0';
        dir = strtok(NULL, ":");
    }

    // if no file found in any directory, return error
    if (full_path[0] == '\0') {
        errno = ENOENT;
        return -1;
    }

    // fork a child process
    pid_t child = fork();
    if (child == -1) {
        return -1;
    }

    // replacing this child process with the new program
    if (child == 0) {
        execve(full_path, argv, envp);
        exit(127);
    }

    // inside the parent process, store the child's pid
    *pid = child;

    return 0;
}

//////////////
// SUBSET 4 //
//////////////

int cs1521_fflush(cs1521_FILE *stream) {
    (void) stream;

    cs1521_printf("TODO: implement cs1521_fflush (SUBSET 4)\n");

    return -1;
}

int cs1521_fpurge(cs1521_FILE *stream) {
    (void) stream;

    cs1521_printf("TODO: implement cs1521_fpurge (SUBSET 4)\n");

    return -1;
}

int cs1521_setvbuf(cs1521_FILE *stream, char *buf, int type, size_t size) {
    (void) stream;
    (void) buf;
    (void) type;
    (void) size;

    cs1521_printf("TODO: implement cs1521_setvbuf (SUBSET 4)\n");

    return -1;
}

//////////////////////
// HELPER FUNCTIONS //
//////////////////////


//////////////
// PROVIDED //
//////////////

#define BYTES_IN_UNSIGNED_INT 4
#define BYTES_IN_UNSIGNED_LL 8
#define HEX_DIGITS_IN_BYTE 2
#define BITS_IN_HEX_DIGIT 4

void print_string(char *s);
void print_char(char c);
void print_dec(int x);
void print_hex(unsigned int x);
void print_ptr(unsigned long long ptr);

/** 
 * Basic implementation of printf. Supports format specifiers 
 * %d, %c, %x, %p, and %s. Padding is NOT supported.
 * 
 * This is used by autotests, so feel free to change or improve it but don't break 
 * the existing functionality. Do NOT implement buffering for printf. Do NOT use cs1521_stdout for printf.
 *
 * You may use this to debug your code but not to implement any functionality.
 * 
 * @param format        the format string
 * @param ...           variable number of format arguments
 */
void cs1521_printf(char *format, ...) {
    va_list args;
    va_start(args, format);

    char *s = format;
    while (*s) {
        if (*s != '%') {
            print_char(*s);
            s++;
            continue;
        }

        /* handle %% */
        if (*(s + 1) == '%') {
            print_char('%');
            s += 2;
            continue;
        }
        
        /* %d */
        if (*(s + 1) == 'd') {
            print_dec(va_arg(args, int));
            s += 2;
            continue;
        }

        /* %c */
        if (*(s + 1) == 'c') {
            print_char(va_arg(args, int));
            s += 2;
            continue;
        }

        /* %s */
        if (*(s + 1) == 's') {
            print_string(va_arg(args, char*));
            s += 2;
            continue;
        }

        /* %x */
        if (*(s + 1) == 'x') {
            print_hex(va_arg(args, unsigned int));
            s += 2;
            continue;
        }

        /* %p */
        if (*(s + 1) == 'p') {
            print_ptr(va_arg(args, unsigned long long));
            s += 2;
            continue;
        }
        
        /* bad specifier: fail loudly */
        cs1521_printf("\nprintf: bad format string: \"%s\"\n", format, s);
        va_end(args);
        exit(1);
    }

    va_end(args);
}

void print_string(char *s) {
    if (s == NULL) {
        print_string("(null)");
        return;
    }

    for (; *s; s++) {
        print_char(*s);
    }
}

void print_dec(int x) {
    long long magnitude = 1;

    /* find magnitude of x */
    while (x / magnitude) {
        magnitude *= 10;
    }
    magnitude /= 10;


    if (magnitude == 0) {
        print_char('0');
        return;
    }

    if (x < 0) {
        print_char('-');
        x *= -1;
    }

    /* print each decimal digit, largest to smallest */
    while (magnitude > 0) {
        int digit = x / magnitude;
        x -= (digit * magnitude);
        print_char(digit + '0');
        magnitude /= 10;
    }
}


void print_hex(unsigned int x) {
    int printed_something = false;
    
    /* loop from left to right over each hex digit */
    int num_digits = BYTES_IN_UNSIGNED_INT * HEX_DIGITS_IN_BYTE;
    for (int i = 0; i < num_digits; i++) {
        int shift = (num_digits - i - 1) * BITS_IN_HEX_DIGIT;
        uint32_t mask = 0xFu << shift;
        int digit = (x & mask) >> shift;

        if (digit == 0 && !printed_something) {
            continue;
        }

        if (digit < 10) {
            print_char(digit + '0');
        } else {
            print_char(digit + 'a' - 10);
        }

        printed_something = true;
    }

    if (!printed_something) {
        print_char('0');
    }
}

void print_ptr(unsigned long long ptr) {
    print_char('0');
    print_char('x');

    int printed_something = false;
    
    /* loop from left to right over each hex digit */
    int num_digits = BYTES_IN_UNSIGNED_LL * HEX_DIGITS_IN_BYTE;
    for (int i = 0; i < num_digits; i++) {
        int shift = (num_digits - i - 1) * BITS_IN_HEX_DIGIT;
        uint64_t mask = 0xFllu << shift;
        int digit = (ptr & mask) >> shift;

        if (digit == 0 && !printed_something) {
            continue;
        }

        if (digit < 10) {
            print_char(digit + '0');
        } else {
            print_char(digit + 'a' - 10);
        }

        printed_something = true;
    }

    if (!printed_something) {
        print_char('0');
    }
}

void print_char(char c) {
    /* write to stdout (file descriptor 1)*/
    write(1, &c, 1);
}