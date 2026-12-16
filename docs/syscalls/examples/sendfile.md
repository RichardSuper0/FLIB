# sendfile

Syscall **40** · kernel `sys_sendfile` · source [`srcs/40.inc`](../../../srcs/40.inc)

```text
sendfile out_fd, in_fd, offset, count
```

Copies data between descriptors inside the kernel.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `out_fd` | `rdi` | value | destination descriptor |
| `in_fd` | `rsi` | value | source descriptor |
| `offset` | `rdx` | pointer | input offset pointer, `0` = current |
| `count` | `r10` | value | bytes to copy |

**Returns:** `rax` = number of bytes, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    sendfile 1, 64, p_offset, 64
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_offset rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, 64
    mov r12, p_offset
    mov r13, 64
    sendfile rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_offset rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    sendfile 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_offset rb 256
```
