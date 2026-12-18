#ifndef starscript_chunk_h
#define starscript_chunk_h
#include "common.h"
#include "value.h"

typedef enum {
  OP_CONSTANT, // know which constant to load
  OP_NEGATE,
  OP_RETURN, // return from the current function
} OpCode;

typedef struct {
  int count;
  int capacity;
  uint8_t *code;
  int *lines;
  ValueArray constants; // store constants
} Chunk;

void initChunk(Chunk *chunk); // a constructor of sort
void freeChunk(Chunk *chunk);
void writeChunk(Chunk *chunk, uint8_t byte, int line);
int addConstant(Chunk *chunk,
                Value value); // helper to add new constants to chunk

#endif
