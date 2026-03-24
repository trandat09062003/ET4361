/*
 * Exercise 3
 * Print a set of files, starting each one on a new page,
 * with a title and a running page count for each file.
 *
 * We simulate pages using a fixed number of lines per page
 * and insert a form-feed character ('\f') between pages.
 */

#include <stdio.h>
#include <stdlib.h>

#define LINES_PER_PAGE 40

static void print_file(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror(filename);
        return;
    }

    int page = 1;
    int line_in_page = 0;
    int c;

    /* Start first page with header */
    printf("File: %s\tPage: %d\n", filename, page);
    line_in_page = 1;

    while ((c = fgetc(fp)) != EOF) {
        putchar(c);
        if (c == '\n') {
            line_in_page++;
            if (line_in_page >= LINES_PER_PAGE) {
                /* new page */
                putchar('\f'); /* form feed */
                page++;
                printf("File: %s\tPage: %d\n", filename, page);
                line_in_page = 1;
            }
        }
    }

    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s file1 [file2 ...]\n", argv[0]);
        return 1;
    }

    for (int i = 1; i < argc; i++) {
        if (i > 1) {
            /* ensure each file starts on a new page */
            putchar('\f');
        }
        print_file(argv[i]);
    }

    return 0;
}

