#ifndef starscript_value_h
#define starscript_value_h

typedef double Value;

typedef struct {
  int capacity;  // slots allocated
  int count;     // slots used
  Value *values; // pointer to the heap block values
} ValueArray;    // the pool itself

void initValueArray(ValueArray *array);
void writeValueArray(ValueArray *array, Value value);
void freeValueArray(ValueArray *array);
void printValue(Value value);

#endif
