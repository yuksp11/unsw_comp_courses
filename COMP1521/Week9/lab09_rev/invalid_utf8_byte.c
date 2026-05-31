// Given an UTF-8 string, return the index of the first invalid byte.
// If there are no invalid bytes, return -1.

int codepoint_width(char *codepoint) {

    if ((*codepoint & 0b10000000) == 0b00000000) return 1;
    if ((*codepoint & 0b11100000) == 0b11000000) return 2;
    if ((*codepoint & 0b11110000) == 0b11100000) return 3;
    if ((*codepoint & 0b11111000) == 0b11110000) return 4;
    return 0;
}

// Do NOT change this function's return type or signature.
int invalid_utf8_byte(char *utf8_string) {
    int i = 0;
    while (utf8_string[i] != '\0') {
        int width = codepoint_width(&utf8_string[i]);
        if (width == 0) return i;
        for (int j = 1; j < width; j++) {
            // Check that continuation bytes are valid -> 10xxxxxx
            // a mask that isolates the top 2 bits
            if ((utf8_string[i + j] & 0b11000000) != 0b10000000) return i + j;
        }
        i += width;
    }
    
    return -1;
}
