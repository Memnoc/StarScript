#ifndef starscript_memory_h
#define starscript_memory_h

#include "common.h"

/**
 * Calculate a new capacity based on a given current capacity
 * Scalability is ensured by growing by a factor of two:
 * 8-16-32, etc.
 * Could have gone 1.5 as well, common choice
 *
 * We reduce memory work by jumping at 8 from 0 if the current
 * capacity is such, so we gain some speed by reducing waste
 * when the array is very small.
 *
 * // WARN: The number 8 is arbitrary and not based on any real world
 * usage - this threshold should be reviewed at some point.
 **/
#define GROW_CAPACITY(capacity) ((capacity) < 8 ? 8 : (capacity) * 2)

/**
 * Calculate a new capacity based on current capacity
 * Pretties up a function call to reallocate() that does
 * the heavy lifting, also will be used for all of
 * the dynamic memory management.
 * // INFO: we route all through a single function
 * because it serves the garbage collector well
 **/
#define GROW_ARRAY(type, pointer, oldCount, newCount)                          \
  (type *)reallocate(pointer, sizeof(type) * (oldCount),                       \
                     sizeof(type) * (newCount))

#define FREE_ARRAY(type, pointer, oldCount)                                    \
  reallocate(pointer, sizeof(type) * (oldCount), 0)

void *reallocate(void *pointer, size_t oldSize, size_t newSize);

#endif // !starscript_memory_h
