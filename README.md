# StarScript

> A bytecode virtual machine written in C, built while working through
> [Crafting Interpreters](https://craftinginterpreters.com/) — and the seed of a language of my own.

![GitHub issues](https://img.shields.io/github/issues/Memnoc/StarScript)
![GitHub forks](https://img.shields.io/github/forks/Memnoc/StarScript)
![GitHub stars](https://img.shields.io/github/stars/Memnoc/StarScript)
![GitHub license](https://img.shields.io/github/license/Memnoc/StarScript)
![GitHub last commit](https://img.shields.io/github/last-commit/Memnoc/StarScript)

## About

StarScript is my exploration of how programming languages work from the inside: bytecode,
virtual machines, memory management, and everything else that usually hides behind the compiler.

The plan, in three acts:

1. **Follow the book** — implement clox from Robert Nystrom's *Crafting Interpreters*.
2. **Expand** — add features and ideas of my own as inspiration strikes.
3. **Reinvent** — once I'm confident in the topic (and in C), re-implement the whole thing with my own spin.

The language of choice is C, which I've come to really like in mostly unexpected ways.

## What works today

The stack-based VM core is up and running:

- **Bytecode chunks** — dynamic arrays of instructions with a constant pool and line information
- **Instructions** — `OP_CONSTANT`, `OP_NEGATE`, `OP_RETURN`
- **Disassembler** — human-readable dumps of any chunk
- **Execution tracing** — the VM prints each instruction and the stack as it runs (toggled via `DEBUG_TRACE_EXECUTION` in `common.h`)

Running the current test chunk looks like this:

```text
== test chunk ==
0000  123 OP_CONSTANT         0 '1.2'
0002   | OP_NEGATE
0003   | OP_RETURN

0000  123 OP_CONSTANT         0 '1.2'
      [ 1.2 ]
0002   | OP_NEGATE
      [ -1.2 ]
0003   | OP_RETURN
-1.2
```

## Building

You'll need [CMake](https://cmake.org/) 3.25+ and a C99 compiler.

Each build type lives in its own folder. Always run the binary that matches
the preset you built.

| Preset | Use it for | Binary |
| --- | --- | --- |
| `debug` | Everyday development (AddressSanitizer + UndefinedBehaviorSanitizer) | `./build/debug/bin/starscript` |
| `release` | Measuring speed (optimized, no sanitizers) | `./build/release/bin/starscript` |

### Debug (use this day to day)

First time, or after adding or removing a `.c` file:

```sh
cmake --workflow --preset debug && ./build/debug/bin/starscript
```

Every other change:

```sh
cmake --build --preset debug && ./build/debug/bin/starscript
```

### Release

```sh
cmake --workflow --preset release && ./build/release/bin/starscript
```

### What each command does

- `cmake --workflow --preset X` configures and builds. It does not run anything.
- `cmake --build --preset X` only rebuilds. Use it after the first workflow run.
- `./build/X/bin/starscript` runs the program.

### Without presets (CMake 3.10 to 3.24)

```sh
cmake -B build && cmake --build build && ./build/bin/starscript
```

This build has no sanitizers and no optimization.

## Project layout

```text
src/
├── main.c      Entry point — builds a test chunk and hands it to the VM
├── chunk.c/h   Bytecode chunks: opcodes, instruction arrays, constant pool
├── value.c/h   The Value type and dynamic value arrays
├── vm.c/h      The virtual machine: stack, instruction pointer, run loop
├── debug.c/h   Chunk and instruction disassembler
├── memory.c/h  Allocation helpers behind all the dynamic arrays
└── common.h    Shared includes and debug flags
```

For a more detailed walkthrough of each file, see [dev_notes.md](dev_notes.md).

## Roadmap

Roughly following the book, then wandering off:

- [x] Bytecode chunks and a disassembler
- [x] A stack-based virtual machine
- [ ] Arithmetic instructions
- [ ] Scanner and compiler (from source code to bytecode)
- [ ] A REPL
- [ ] Strings, globals, locals
- [ ] Control flow, functions, closures
- [ ] Garbage collection
- [ ] Classes and instances
- [ ] StarScript's own ideas ✨

## Resources

- [Crafting Interpreters](https://craftinginterpreters.com/) by Robert Nystrom — the book this all started from
- [My workflow for following Crafting Interpreters](https://tung.github.io/posts/my-workflow-for-following-crafting-interpreters/) — a great companion blog post
- [Big list of Lox implementations](https://github.com/munificent/craftinginterpreters/wiki/Lox-Implementations)
- [linenoise](https://github.com/antirez/linenoise) — line editing library I plan to use for the REPL
- [utest.h](https://www.duskborn.com/utest_h/) and [ubench.h](https://github.com/sheredom/ubench.h) — single-header testing and benchmarking frameworks for C

## License

This implementation of clox, like the code it is based on, is available under the MIT license,
copyright Matteo Stara — see [LICENSE](LICENSE).

The original clox code is also MIT licensed, copyright Robert Nystrom —
see [LICENSE.clox.txt](LICENSE.clox.txt).
