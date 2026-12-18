#include "chunk.h"
#include "memory.h"
#include "value.h"
#include <stdint.h>

// We intialize the dynamic array empty
void initChunk(Chunk *chunk) {
  chunk->count = 0;
  chunk->capacity = 0;
  chunk->code = NULL;
  chunk->lines = NULL;
  initValueArray(&chunk->constants); // initialize constant list
}

void freeChunk(Chunk *chunk) {
  FREE_ARRAY(uint8_t, chunk->code, chunk->capacity); // deallocation
  FREE_ARRAY(int, chunk->lines, chunk->capacity);    // deallocation
  freeValueArray(&chunk->constants);                 // free constants
  initChunk(chunk);
}

/* We need a new function to append a byte
 * at the end of the chunk so we can grow the array
 */
void writeChunk(Chunk *chunk, uint8_t byte, int line) {
  if (chunk->capacity < chunk->count + 1) {
    int oldCapacity = chunk->capacity;
    chunk->capacity = GROW_CAPACITY(oldCapacity);
    chunk->code =
        GROW_ARRAY(uint8_t, chunk->code, oldCapacity, chunk->capacity);
    chunk->lines = GROW_ARRAY(int, chunk->lines, oldCapacity, chunk->capacity);
  }
  chunk->code[chunk->count] = byte;
  chunk->lines[chunk->count] = line;
  chunk->count++;
}

/*
 * Nice helper to avoid the compiler
 * writing directly inside of the pool of values
 */
int addConstant(Chunk *chunk, Value value) {
  writeValueArray(&chunk->constants, value);
  return chunk->constants.count - 1;
}
