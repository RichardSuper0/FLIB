# About FLIB

**FLIB** is a macro standard library for **FASM 1** (flat assembler 1.73.35) on **Linux x86-64**. It gives you every system call of the kernel as a macro. Each macro expands inline into the shortest instruction sequence that loads its arguments and executes `syscall`.

## Goals

In order of priority:

1. **Minimum size.** Each argument is loaded with the smallest instruction that is correct for its value. Registers already holding the right value are not reloaded.
2. **Maximum speed.** No function calls, no call frames, no stack cleanup, no runtime library. The code is what the macro says and nothing else.
3. **Minimal source.** One macro per syscall, with the argument names of the kernel.

## What you get

- **369 macros**, one for every native x86-64 syscall that Linux 7.3 implements. The 17 numbers that the kernel only answers with `-ENOSYS` have no macro.
- **Documentation for each syscall**: signature, parameters, return value and three or more complete examples. See [syscalls/documentation.md](syscalls/documentation.md).
- **A technical reference** for the calling convention, the byte-level rules and the value tracker: [flib.md](flib.md).

## Requirements

- Linux x86-64.
- [FASM 1](https://flatassembler.net/) version **1.73.35** or later. The library is tested with 1.73.35.
- No runtime, no linker, no extra tools.

## Quick start

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    print 1, msg, msg_len
    exit

segment readable writeable

msg db 'Hello, FLIB!', 10
msg_len = $ - msg
```

Put the FLIB folder next to your source and include `std.inc`, or set the `INCLUDE` environment variable:

```sh
INCLUDE=/path/to/FLIB fasm program.asm program
```

## Repository layout

| Path | Content |
| :--- | :--- |
| `std.inc` | Entry point. Only includes `srcs/loader.inc`. |
| `srcs/loader.inc` | Includes `utils.inc`, then every syscall file in numerical order. |
| `srcs/utils.inc` | Helpers and the value tracker. |
| `srcs/<number>.inc` | One file per syscall, named by its number. |
| `docs/about.md` | This file. |
| `docs/flib.md` | Technical reference. |
| `docs/syscalls/documentation.md` | Index of all syscalls. |
| `docs/syscalls/examples/<name>.md` | Documentation and examples of one syscall. |

## Versions

FLIB uses three numbers, written **generation.version.patch**:

| Part | Meaning | When it changes |
| :--- | :--- | :--- |
| **Generation** | Major version. | A change that breaks existing code, such as a renamed macro or a different argument order. |
| **Version** | Minor version. | New syscalls or features, compatible with the previous version of the same generation. |
| **Patch** | Fix. | A correction that does not change any documented behaviour. |

The current version is **1.0.0**.

## Changelog

### 1.0.0

- First release.
- 369 syscall macros for Linux 7.3 (x86-64).
- Per-argument encoding with the smallest form, and the known-value tracker.
- Documentation: about, technical reference, index and one example file per syscall.
