#include "chunk.h"
#include "debug.h"
#include "vm.h"

int main(int argc, char *argv[]) {
  initVM();

  Chunk chunk;
  initChunk(&chunk);

  /**
   * Hand-compile instructions in test chunk
   **/
  int constant = addConstant(&chunk, 1.2); // adding constant value to the pool

  writeChunk(&chunk, OP_CONSTANT, 123);
  writeChunk(&chunk, constant, 123);
  writeChunk(&chunk, OP_NEGATE, 123);

  writeChunk(&chunk, OP_RETURN, 123);

  /**
   * Disassembler for debuggins purposes
   **/
  disassembleChunk(&chunk, "test chunk");
  interpret(&chunk); // VM entry point
  freeVM();
  freeChunk(&chunk);

  return 0;
}
