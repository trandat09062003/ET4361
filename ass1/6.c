#include <stdio.h>

static void print_label(int ch) {
  if (ch == '\n')
    printf("\\n");
  else if (ch == '\t')
    printf("\\t");
  else if (ch == ' ')
    printf("' '");
  else if (ch >= 32 && ch <= 126)
    printf("'%c'", ch);
  else
    printf("0x%02X", (unsigned)ch);
}

int main(void) {
  unsigned long freq[128] = {0};
  int c;

  while ((c = getchar()) != EOF) {
    if ((unsigned char)c < 128) freq[(unsigned char)c]++;
  }

  unsigned long max = 0;
  for (int i = 0; i < 128; i++) if (freq[i] > max) max = freq[i];

  if (max == 0) {
    puts("No input.");
    return 0;
  }

  const int width = 50; /* max bar width */
  puts("Character frequency histogram:");
  for (int i = 0; i < 128; i++) {
    if (freq[i] == 0) continue;

    print_label(i);
    printf(" (%lu): ", freq[i]);

    int bar = (int)((freq[i] * (unsigned long)width) / max);
    if (bar == 0) bar = 1;
    for (int j = 0; j < bar; j++) putchar('#');
    putchar('\n');
  }

  return 0;
}

