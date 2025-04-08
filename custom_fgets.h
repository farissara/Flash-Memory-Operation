#ifndef CUSTOM_FGETS_H
#define CUSTOM_FGETS_H

#include <stdio.h>

// Custom fgets to handle user input safely in terminal-based environments
char* custom_fgets(char* str, int n, FILE* stream);

#endif // CUSTOM_FGETS_H
