# pidfd_getfd

Syscall **438** · kernel `sys_pidfd_getfd` · source [`srcs/438.inc`](../../../srcs/438.inc)

```text
pidfd_getfd pidfd, fd, flags
```

Duplicates a descriptor of another process.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `pidfd` | `rdi` | value | `int` |
| `fd` | `rsi` | value | `int` |
| `flags` | `rdx` | value | `unsigned int` |

**Returns:** `rax` = new file descriptor, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    pidfd_getfd 1, 3, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, 3
    mov r12, 0
    pidfd_getfd rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    pidfd_getfd 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
