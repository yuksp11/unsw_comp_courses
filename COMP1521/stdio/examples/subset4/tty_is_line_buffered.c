#define _XOPEN_SOURCE 600
#include <stdlib.h>

#include "../../cs1521_stdio.h"
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

int main(void) {
    char *pts; /* pseudo-terminal slave */
    int ptm; /* pseduo-terminal master */
    ptm = open("/dev/ptmx", O_RDWR | O_NONBLOCK);
    if (ptm == -1) {
        cs1521_printf("failed to create pseudoterminal master\n");
        return 1;
    }

    int err = grantpt(ptm);
    if (err) {
        cs1521_printf("failed to create pseudo-terminal slave\n");
        return 1;
    }

    err = unlockpt(ptm);
    if (err) {
        cs1521_printf("failed to initialise pseduo-terminal slave\n");
        return 1;
    }

    pts = ptsname(ptm);
    if (pts == NULL) {
        cs1521_printf("failed to get name for pseudo-terminal slave\n");
        return 1;
    }

    cs1521_FILE *f = cs1521_fopen(pts, "w");
    if (f == NULL) {
        cs1521_printf("failed fopen(pts, \"w\")\n");
        return 1;
    }


    cs1521_printf("calling fputs()\n");

    err = cs1521_fputs("hello world!", f);
    if (err == cs1521_EOF) {
        cs1521_printf("failed fputs()\n");
        return 1;
    }


    char buf[1024] = {0};
    ssize_t nbytes = read(ptm, buf, 1024);

    if (nbytes < 0 && errno != EAGAIN) {
        cs1521_printf("failed read()\n");
        return 1;
    }

    cs1521_printf("buf=\"%s\"\n", buf);

    cs1521_printf("calling fputc()\n");

    err = cs1521_fputc('\n', f);
    if (err == cs1521_EOF) {
        cs1521_printf("failed fputc()\n");
        return 1;
    }

    memset(buf, 0, 1024);
    nbytes = read(ptm, buf, 1024);

    if (nbytes < 0 && errno != EAGAIN) {
        cs1521_printf("failed read()\n");
        return 1;
    }

    cs1521_printf("buf=\"%s\"\n", buf);

    cs1521_printf("calling fclose()\n");

    err = cs1521_fclose(f);
    if (err) {
        cs1521_printf("failed fclose()\n");
        return 1;
    }

    return 0;
}

/* 
 *
 * !!WARNING!! 
 * Herein lies some detail about how the terminal works
 * which is NOT covered and certainly NOT assessed by COMP1521.
 * !!WARNING!!
 *
 * This example contains code to create a pseudoterminal
 * device. This is done to test that your implementation checks
 * (using isatty) whether the opened file is a terminal or not
 * and appropriately performs line-buffering instead of
 * the typical full-buffering behaviour.
 * 
 * This code is, of course, not in the scope of COMP1521.
 * You may however find it interesting as this is what
 * your terminal emulator (the application which the
 * shell runs inside of) uses to implement stdin, stdout
 * and stderr. 
 * 
 * The pseudo-terminal device is essentially a two-channel pipe:
 *
 *       pseudo-terminal device
 *         +-----------------+
 *  -> PTM | ------------->  | PTS ->
 *  <- PTM | <-------------  | PTS <-
 *         +-----------------+
 * 
 * PTM and PTS are each one device file created by the operating system
 * which exists solely to interact with this pseduo-terminal device.
 * 
 * One channel writes into the PTM file and is then read out of PTS file. 
 * The other writes into the PTS file and is read out of the PTM file.
 * 
 * Typically the terminal emulator will obtain keyboard input
 * from the operating system and write keystrokes into the PTM file.
 * 
 * keyboard          terminal
 * input     ---->   emulator   ----> PTM
 * 
 * It will also read output from the PTM file, which it 
 * renders to the terminal window (i.e. on your screen).
 * 
 * screen   <----- terminal  <-----  PTM
 *                 emulator
 * 
 * The shell itself (bash, for example) then reads from the 
 * PTS file to obtain the letters you type (as standard input), and
 * writes to the PTS file all program output (as standard output or 
 * standard error).
 * 
 * Therefore STDIN, STDOUT, and STDERR (file descriptors 0, 1, 2) all
 * reference the same underyling PTS file.
 * 
 * 
 * Overall this looks like:
 *  
 * keyboard          terminal
 * input     ---->   emulator   ----> PTM ----> PTS ---> STDIN
 *
 * screen   <----- terminal  <-----  PTM  <---- PTS <--- STDOUT/STDERR
 *                 emulator
 * 
 * Any programs run in the terminal will be given the 
 * same handles to the PTS file, so once they are 
 * running they will be effectively reading input from the keyboard and 
 * effectively writing output to the terminal emulator window (your screen).
 * 
 *  ---------------------------------------------------------- 
 * 
 *                a pseudo-terminal
 *                    device
 *                       |
 *                       v
 *               +--------------+                     +--------+
 * keystrokes -> | PTM ---> PTS | -> STDIN         -> | bash   |
 * screen     <- | PTM <--- PTS | <- STDOUT/STDERR <- | shell  |
 *             ^ +--------------+                     +--------+
 *             |
 *         managed by your
 *       terminal emulator
 * 
 *  ---------------------------------------------------------- 
 *  Running a program...
 *  ---------------------------------------------------------- 
 * 
 *                a pseudo-terminal
 *                    device
 *                       |
 *                       v
 *               +--------------+                     +----------+
 * keystrokes -> | PTM ---> PTS | -> STDIN         -> | new      |
 * screen     <- | PTM <--- PTS | <- STDOUT/STDERR <- | program  |
 *             ^ +--------------+                     +----------+
 *             |
 *         managed by your
 *       terminal emulator
 *
 *  ---------------------------------------------------------- 
 * Program finishes executing (back to command prompt)...
 *  ---------------------------------------------------------- 
 * 
 *                a pseudo-terminal
 *                    device
 *                       |
 *                       v
 *               +--------------+                     +--------+
 * keystrokes -> | PTM ---> PTS | -> STDIN         -> | bash   |
 * screen     <- | PTM <--- PTS | <- STDOUT/STDERR <- | shell  |
 *             ^ +--------------+                     +--------+
 *             |
 *         managed by your
 *       terminal emulator
 * 
 *  ---------------------------------------------------------- 
 * 
 * !!WARNING!! 
 * Herein lies some detail about how the terminal works
 * which is NOT covered and certainly NOT assessed by COMP1521.
 * !!WARNING!!
 * 
 */
