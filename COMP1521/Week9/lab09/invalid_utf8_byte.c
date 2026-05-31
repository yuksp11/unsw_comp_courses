// Given an UTF-8 string, return the index of the first invalid byte.
// If there are no invalid bytes, return -1.
#include <stddef.h>

// Do NOT change this function's return type or signature.
int invalid_utf8_byte(char *utf8_string) {
    int i = 0;

    while (utf8_string[i] != '\0') {
        unsigned char byte = (unsigned char)utf8_string[i];
        int num_continuation;
 
        if ((byte & 0x80) == 0x00) {
            // 0xxxxxxx single byte ASCII, always valid
            num_continuation = 0;
 
        } else if ((byte & 0xE0) == 0xC0) {
            // 110xxxxx start of a 2-byte sequence
            num_continuation = 1;
 
        } else if ((byte & 0xF0) == 0xE0) {
            // 1110xxxx start of a 3-byte sequence
            num_continuation = 2;
 
        } else if ((byte & 0xF8) == 0xF0) {
            // 11110xxx start of a 4-byte sequence
            num_continuation = 3;
 
        } else {
            // 10xxxxxx: stray continuation byte
            // 11111xxx: not valid in UTF-8
            return i;
        }

        i++;

        // Check expected continuation bytes 
        for (int j = 0; j < num_continuation; j++) {
            if (utf8_string[i] == '\0') {
                // Sequence incomplete 
                // return index of null terminator
                return i;
            }
            unsigned char cont = (unsigned char)utf8_string[i];
            if ((cont & 0xC0) != 0x80) {
                // Expected 10xxxxxx but got something else
                return i;
            }
            i++;
        }
    }
    return -1;
}
