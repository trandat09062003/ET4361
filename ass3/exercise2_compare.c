/*
 * Exercise 2
 * Compare two text files line by line and print the
 * first line where they differ.
 *
 * Usage:
 *   compare file1 file2
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 1024

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s file1 file2\n", argv[0]);
        return 1;
    }

    const char *name1 = argv[1];
    const char *name2 = argv[2];

    FILE *f1 = fopen(name1, "r");
    if (f1 == NULL) {
        perror(name1);
        return 1;
    }

    FILE *f2 = fopen(name2, "r");
    if (f2 == NULL) {
        perror(name2);
        fclose(f1);
        return 1;
    }

    char line1[MAX_LINE];
    char line2[MAX_LINE];
    long line_no = 1;
    int diff_found = 0;

    while (1) {
        char *r1 = fgets(line1, sizeof line1, f1);
        char *r2 = fgets(line2, sizeof line2, f2);

        if (r1 == NULL && r2 == NULL) {
            break; /* both EOF and no difference */
        }

        if (r1 == NULL || r2 == NULL || strcmp(line1, line2) != 0) {
            printf("Files differ at line %ld\n", line_no);
            if (r1 != NULL) {
                printf("%s: %s", name1, line1);
                if (strchr(line1, '\n') == NULL) {
                    putchar('\n');
                }
            } else {
                printf("%s: <EOF>\n", name1);
            }

            if (r2 != NULL) {
                printf("%s: %s", name2, line2);
                if (strchr(line2, '\n') == NULL) {
                    putchar('\n');
                }
            } else {
                printf("%s: <EOF>\n", name2);
            }

            diff_found = 1;
            break;
        }

        line_no++;
    }

    if (!diff_found) {
        printf("Files are identical.\n");
    }

    fclose(f1);
    fclose(f2);
    return diff_found ? 1 : 0;
}

