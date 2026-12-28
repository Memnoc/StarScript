#include <stdio.h>

int main(void) {

  double d = 1.5;
  double e = 2.5;
  double *r = &d;
  printf("&d=%p &e=%p\n\n", (void *)&d, (void *)&e);

  printf("start r=%p d=%.1f e=%.1f\n", (void *)r, d, e);
  *r = e;
  printf("*r = e r=%p d=%.1f e=%.1f\n", (void *)r, d, e);
  r = &e;
  printf("r = &e r=%p d=%.1f e=%.1f\n", (void *)r, d, e);
  *r = 7.0;
  printf("*r = 7 r=%p d=%.1f e=%.1f\n", (void *)r, d, e);

  return 0;
}
