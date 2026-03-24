/*
 * Exercise 1
 * Program converts characters read from stdin.
 * - If the program name (argv[0]) contains "upper", it converts to upper case.
 * - Otherwise, it converts to lower case.
 */

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[]) {
    int to_upper = 0;

    if (argc > 0 && argv[0] != NULL) {
        if (strstr(argv[0], "upper") != NULL) {
            to_upper = 1;
        }
    }

    int c;
    while ((c = getchar()) != EOF) {
        if (to_upper) {
            c = toupper((unsigned char)c);
        } else {
            c = tolower((unsigned char)c);
        }
        putchar(c);
    }

    return 0;
}

