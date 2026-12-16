# munlockall

Syscall **152** · kernel `sys_munlockall` · source [`srcs/152.inc`](../../../srcs/152.inc)

```text
munlockall
```

Unlocks all pages of the process.

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Plain call

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    munlockall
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
    munlockall
    mov rbx, rax
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
