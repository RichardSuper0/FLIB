# fork

Syscall **57** · kernel `sys_fork` · source [`srcs/57.inc`](../../../srcs/57.inc)

```text
fork
```

Creates a child process.

**Returns:** `rax` = child pid in the parent, `0` in the child, or `-errno`.

## Examples

### 1. Plain call

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    fork
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```

### 2. Keep the result in rbx

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    fork
    mov rbx, rax
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
