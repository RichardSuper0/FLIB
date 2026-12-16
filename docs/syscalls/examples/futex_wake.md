# futex_wake

Syscall **454** · kernel `sys_futex_wake` · source [`srcs/454.inc`](../../../srcs/454.inc)

```text
futex_wake uaddr, mask, nr, flags
```

Wakes waiters on a futex.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `uaddr` | `rdi` | pointer | `void *` |
| `mask` | `rsi` | value | `unsigned long` |
| `nr` | `rdx` | value | `int` |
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
    futex_wake p_uaddr, 64, 4096, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_uaddr rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_uaddr
    mov rbp, 64
    mov r12, 4096
    mov r13, 0
    futex_wake rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_uaddr rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    futex_wake 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_uaddr rb 256
```
