# vfork

Syscall **58** · kernel `sys_vfork` · source [`srcs/58.inc`](../../../srcs/58.inc)

```text
vfork
```

Creates a child that shares memory until it execs or exits.

**Returns:** `rax` = child pid in the parent, `0` in the child, or `-errno`.

## Examples

### 1. Plain call

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    vfork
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
    vfork
    mov rbx, rax
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
