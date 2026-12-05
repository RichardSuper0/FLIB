# FLIB

FLIB is a macro-based Linux x86-64 standard library for FASM 1. Every syscall is a macro that expands inline into the smallest and fastest instruction sequence, with no helper functions and no call frames.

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

To see every macro, its parameters and examples, go to [📃 Syscall Documentation](docs/syscall.md).
