#include <stdio.h>

#define squared1(x) x*x
#define squared2(x) (x*x)
#define squared3(x) (x)*(x)
#define squared4(x) ((x)*(x))

int main(void) {
  double ans1 = 18.0 / squared1(2 + 1);
  double ans2 = 18.0 / squared2(2 + 1);
  double ans3 = 18.0 / squared3(2 + 1);
  double ans4 = 18.0 / squared4(2 + 1);

  printf("Exercise 1: double ans = 18.0/squared(2+1)\n\n");
  printf("1) #define squared(x) x*x        => ans = %.10g\n", ans1);
  printf("2) #define squared(x) (x*x)      => ans = %.10g\n", ans2);
  printf("3) #define squared(x) (x)*(x)    => ans = %.10g\n", ans3);
  printf("4) #define squared(x) ((x)*(x))  => ans = %.10g\n", ans4);

  return 0;
}
