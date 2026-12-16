# vmsplice

Syscall **278** · kernel `sys_vmsplice` · source [`srcs/278.inc`](../../../srcs/278.inc)

```text
vmsplice fd, iov, nr_segs, flags
```

Maps user memory into a pipe.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | `int` |
| `iov` | `rsi` | pointer | `const struct iovec *` |
| `nr_segs` | `rdx` | value | `unsigned long` |
| `flags` | `r10` | value | `unsigned int` |

**Returns:** `rax` = number of items or bytes, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    vmsplice 3, p_iov, 4096, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_iov rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 3
    mov rbp, p_iov
    mov r12, 4096
    mov r13, 0
    vmsplice rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_iov rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    vmsplice 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_iov rb 256
```
