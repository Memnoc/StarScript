#include <stdio.h>

int main(void) {

  int i;
  double a[5];

  int *p = &i;
  double *q = &a[3];

  printf("%p\n", (void *)p);
  printf("%p\n", (void *)q);
  return 0;
}
