#include <stdio.h>

/* (a) Fix: remove trailing ';' after #include */
/* (b) Fix: parameter cannot be 'void arg1' -> use an actual type */
static int function(int arg1) { return arg1 - 1; }

/* (c) Fix: macro definition must not include '=' */
#define MESSAGE "Happy new year!"

int main(void) {
  puts("Exercise 2 fixes:\n");

  puts("(a) Correct: #include <stdio.h>");
  puts("(b) Correct: int function(int arg1) { return arg1-1; }");
  printf("    Example: function(10) = %d\n", function(10));

  puts("(c) Correct: #define MESSAGE \"Happy new year!\"");
  puts("    Output from puts(MESSAGE):");
  puts(MESSAGE);

  return 0;
}

