#include "custom_fgets.h"
#include <stdio.h>

// Custom implementation of fgets that handles backspace and echoing
char* custom_fgets(char* str, int n, FILE* stream) {
    int i = 0;

    // Loop to read character-by-character input
    while (i < n - 1) {
        int ch = getchar(); // Read a single character

        // Handle Enter (newline or carriage return)
        if (ch == '\n' || ch == '\r') {
            str[i] = '\0'; // Null-terminate input
            return str;
        }

        // Handle backspace or delete key
        else if (ch == '\b' || ch == 0x7F) {
            if (i > 0) {
                i--; // Move back one character
                printf("\b \b"); // Remove last character visually
            }
        }

        // Printable ASCII range
        else if (ch >= 32 && ch <= 126) {
            str[i++] = (char)ch;
            printf("%c", ch); // Echo character
        }

        // Non-printable characters are ignored
    }

    str[i] = '\0'; // Null-terminate in case of overflow
    return str;
}
