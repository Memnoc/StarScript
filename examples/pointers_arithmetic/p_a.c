#include <stdio.h>
/**
 * Source:https://www.gnu.org/software/c-intro-and-ref/manual/html_node/Pointer-Arithmetic.html
 */

/*
 * Adding an integer (positive or negative) to a pointer is valid in C.
 * It assumes in an array, and advances or retracts the pointer across
 * as many array elements as the integer specifies.
 *
 * In this example, adding a positive integer advances the pointer
 * to a later element in the same array.
 */
void incrementing_pointers() {
  int array[5] = {45, 29, 104, -3, 123456};
  int elt0, elt1, elt4;

  int *p = &array[0];
  elt0 = *p;

  ++p;
  elt1 = *p;

  p += 3;
  elt4 = *p;

  printf("============================= \n");
  printf("elt0 %d elt1 %d elt4 %d. \n", elt0, elt1, elt4);
}

/*
 * Adding a negative integer retracts the pointer to an earlier
 * element in the same array.
 */
void decremeting_pointers() {
  int array[5] = {45, 29, 104, -3, 123456};
  int elt0, elt3, elt4;

  int *p = &array[4];
  elt4 = *p;

  --p;
  elt3 = *p;

  p -= 3;
  elt0 = *p;

  printf("============================= \n");
  printf("elt0 %d elt3 %d elt4 %d. \n", elt0, elt3, elt4);
}

/*
 * If one pointer value was made by adding an integer to another pointer value,
 * it should be possible to subract the pointer values and
 * recover that integer. That works too in C.
 */
void subract_pointer() {
  int array[5] = {45, 29, 104, -3, 12345};
  int *p0, *p3, *p4;

  int *p = &array[4];
  p4 = p;

  --p;
  p3 = p;

  p -= 3;
  p0 = p;

  printf("============================= \n");
  printf("%td %td %td %td\n", p4 - p0, p0 - p0, p0 - p3);
}

int main() {
  printf("== Pointer Arithmetic \n");
  incrementing_pointers();
  decremeting_pointers();
  subract_pointer();
  return 0;
}
