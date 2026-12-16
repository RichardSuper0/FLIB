# FLIB

**FLIB** is a macro standard library for FASM 1 on Linux x86-64. Every system call of Linux 7.3 is one macro that expands inline into the smallest and fastest instruction sequence. No functions, no call frames, no runtime.

Current version: **1.0.0** (generation.version.patch).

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

## Documentation

- [📖 About FLIB](docs/about.md): goals, requirements, layout, versions and changelog.
- [⚙️ Technical reference](docs/flib.md): calling convention, byte-level rules, the value tracker.
- [📃 Syscall Documentation](docs/syscalls/documentation.md): index of all 369 syscalls, each with examples in [docs/syscalls/examples](docs/syscalls/examples/).
