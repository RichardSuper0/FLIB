# FLIB

FLIB is a macro library for FASM 1 targeting Linux x86-64 (kernel 7.3). Each system call is implemented as an inline macro that expands into compact instruction sequences with assemble-time zero-state register tracking. No function calls, no stack frames, no runtime.

Version: `1.0.0` (`generation.version.patch`)

## Example

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    print 1, msg, msg_len
    exit 0

segment readable writeable

msg db 'Hello, FLIB!', 10
msg_len = \$ - msg
```

## Documentation

- [About FLIB](docs/about.md) - goals, requirements, repository layout, and changelog.
- [Technical Reference](docs/flib.md) - calling convention, byte-level optimization rules, and the register zero-state tracker.
- [Syscall Index](docs/syscalls/documentation.md) - reference and examples for all 371 Linux x86-64 syscalls ([examples](docs/syscalls/examples/)).

## Credits

Architecture, design, and assemble-time register tracking by RichardSuper0. Repetitive syscall macro definitions and initial documentation were generated with AI assistance (Claude) and verified against FASM 1.
