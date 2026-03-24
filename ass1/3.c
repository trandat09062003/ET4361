#include <stdio.h>

int main(void) {
  long blanks = 0, tabs = 0, newlines = 0;
  int c;

  while ((c = getchar()) != EOF) {
    if (c == ' ')
      blanks++;
    else if (c == '\t')
      tabs++;
    else if (c == '\n')
      newlines++;
  }

  printf("blanks:   %ld\n", blanks);
  printf("tabs:     %ld\n", tabs);
  printf("newlines: %ld\n", newlines);
  return 0;
}

