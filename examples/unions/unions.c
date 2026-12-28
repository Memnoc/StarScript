#include <stdbool.h>
#include <stdio.h>

typedef enum { VAL_BOOL, VAL_NUMBER } ValueType;

typedef struct {
  ValueType type;
  union {
    bool boolean;
    double number;
  } as;
} Value;

int main(void) {
  Value v = {.type = VAL_NUMBER, .as.number = 3.5};
  Value r = {.type = VAL_BOOL, .as.boolean = true};

  if (v.type == VAL_NUMBER || r.type == VAL_BOOL) {
    printf("%g\n", v.as.number);
    printf("%s\n", v.as.boolean ? "true" : "false");
  }

  return 0;
}
