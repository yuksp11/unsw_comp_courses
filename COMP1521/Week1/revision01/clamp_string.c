#include <stdio.h>
#include <string.h>

void clamp_string(char *string, int limit) {
    if (strlen(string) <= limit) {
        return;
    }
    // end the string with a null terminating character
    string[limit] = '\0';
}
