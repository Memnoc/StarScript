# Development notes

Working notes on how the pieces of StarScript fit together. The [README](README.md)
covers what the project is and how to build it — this file is about how the code works.

## The big picture

Right now the pipeline is hand-driven: [main.c](src/main.c) hand-compiles a test
chunk of bytecode, disassembles it, and feeds it to the VM. Once the scanner and
compiler exist, they will take over the "produce a chunk" step.

```text
main.c            chunk.c              debug.c            vm.c
  build a   ──▶   Chunk (bytecode ──▶  disassemble  ──▶   interpret():
  test chunk      + constants          for humans         run loop executes
                  + line info)                            one opcode at a time
```

Two core data structures flow through everything:

- **`Chunk`** ([chunk.h](src/chunk.h)) — a dynamic array of bytecode, plus a
  constant pool (`ValueArray`) and a parallel `lines` array mapping each byte
  back to its source line for error reporting.
- **`Value`** ([value.h](src/value.h)) — currently just `typedef double Value;`.
  This will grow into a tagged union once the language gets booleans, nil, and objects.

## Memory protocol

All dynamic arrays in the project grow the same way, through the macros in
[memory.h](src/memory.h):

- `GROW_CAPACITY(cap)` — start at 8 slots, then double. Doubling keeps the
  amortized cost of appends O(1).
- `GROW_ARRAY(type, ptr, oldCount, newCount)` — typed wrapper around `reallocate`.
- `FREE_ARRAY(type, ptr, oldCount)` — frees by "resizing" to zero.

Everything funnels into a single function, `reallocate()` in
[memory.c](src/memory.c): `newSize == 0` frees, anything else `realloc`s (and
exits on out-of-memory). Centralizing every allocation in one place is deliberate —
it's the hook where the garbage collector will later track how much memory is in use.

`GROW_ARRAY` is a macro, not a function, because it takes a *type*: only the
preprocessor can paste it into `sizeof(type)` and the `(type *)` cast.

**Growth in `writeChunk()`:**

1. `capacity < count + 1` — is the array full?
2. If so: save `oldCapacity` (the next line overwrites `capacity`, but
   `GROW_ARRAY` still needs the old size), compute the new size with
   `GROW_CAPACITY`, resize `code` and `lines` with `GROW_ARRAY`.
3. Always: store the byte at `code[count]`, its line at `lines[count]`, `count++`.

Nothing tracks free slots explicitly — `capacity - count` is the free space, and
the `if` re-checks it on every call. After growing 8 → 16, the next 7 calls find
the condition false and go straight to step 3.

## Bytecode chunks

[chunk.c](src/chunk.c) keeps three arrays in lockstep, all indexed by instruction offset:

| Array       | Holds                        |
| ----------- | ---------------------------- |
| `code`      | The bytecode itself          |
| `lines`     | Source line for each byte    |
| `constants` | The chunk's constant pool    |

`writeChunk()` appends a byte (growing `code` and `lines` together), and
`addConstant()` appends to the pool and returns the index — which is what gets
written into the bytecode as `OP_CONSTANT`'s operand.

Current instruction set:

| Opcode        | Operands       | Effect                                |
| ------------- | -------------- | ------------------------------------- |
| `OP_CONSTANT` | constant index | Push `constants[index]` on the stack  |
| `OP_NEGATE`   | —              | Pop, negate, push                     |
| `OP_RETURN`   | —              | Pop and print the result, stop the VM |

## The virtual machine

[vm.c](src/vm.c) declares one global `VM` — simpler than threading a pointer
through every function, at the cost of only ever having one VM per process
(a trade-off the book makes explicit).

The `VM` struct ([vm.h](src/vm.h)) holds:

- `chunk` — the chunk being executed
- `ip` — the *instruction pointer*: a raw `uint8_t*` into `chunk->code`, always
  pointing at the **next** byte to execute
- `stack` / `stackTop` — a fixed array of `STACK_MAX` (256) values, with
  `stackTop` pointing one past the last used slot; `stackTop == stack` means empty

**Stack protocol:** `push()` writes at `stackTop` and increments; `pop()`
decrements and reads. All instructions communicate through this stack — that's
what makes it a stack-based VM (as opposed to a register-based one).

**Dispatch loop:** `run()` is the heart of the VM — an infinite
`for (;;)` around a `switch` on the next opcode:

- `READ_BYTE()` — `(*vm.ip++)`: read the byte at `ip`, advance. The first byte of
  an instruction is always the opcode.
- `READ_CONSTANT()` — reads the next byte as an index into the constant pool.

Both macros are `#undef`'d at the end of `run()` to keep their scope local.

## Debugging aids

- `DEBUG_TRACE_EXECUTION` (defined in [common.h](src/common.h)) makes the run
  loop print the entire stack plus the disassembled current instruction before
  executing each opcode. Comment it out for clean output.
- [debug.c](src/debug.c) implements the disassembler. Output format:

  ```text
  0000  123 OP_CONSTANT         0 '1.2'
  0002   | OP_NEGATE
  ```

  columns: byte offset, source line (`|` = same line as previous instruction),
  opcode name, and for constant instructions the pool index and the value itself.

  Each `disassembleInstruction()` returns the offset of the *next* instruction,
  because instructions have different byte lengths (`OP_CONSTANT` is 2 bytes,
  simple ops are 1).

## Conventions

- Each module is a `.c`/`.h` pair with `starscript_<name>_h` include guards.
- Every dynamic structure follows the same lifecycle: `initX()` zeroes it,
  `writeX()` appends with growth, `freeX()` releases memory and re-inits so the
  struct is safe to reuse.
- [common.h](src/common.h) is the one header everything includes: standard int
  types, `bool`, `size_t`, and project-wide debug flags.
