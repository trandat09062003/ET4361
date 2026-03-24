#include <stdio.h>

int main(void) {
  int c;

  setvbuf(stdout, NULL, _IONBF, 0);

  printf("Nhap tung dong, nhan Enter de xem ket qua (Ctrl+D de thoat):\n\n");

  while (1) {
    printf("> ");   /* nhac dang cho nhap */
    fflush(stdout);

    while ((c = getchar()) != EOF && c != '\n') {
      if (c == '\t') {
        putchar('\\');
        putchar('t');
      } else if (c == '\b') {
        putchar('\\');
        putchar('b');
      } else if (c == '\\') {
        putchar('\\');
        putchar('\\');
      } else {
        putchar(c);
      }
    }

    if (c == EOF) break;
    putchar('\n');   /* xuong dong sau ket qua */
  }

  return 0;
}
