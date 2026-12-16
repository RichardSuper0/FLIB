# futex_requeue

Syscall **456** · kernel `sys_futex_requeue` · source [`srcs/456.inc`](../../../srcs/456.inc)

```text
futex_requeue waiters, flags, nr_wake, nr_requeue
```

Wakes and requeues waiters between futexes.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `waiters` | `rdi` | pointer | `struct futex_waitv *` |
| `flags` | `rsi` | value | `unsigned int` |
| `nr_wake` | `rdx` | value | `int` |
| `nr_requeue` | `r10` | value | `int` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    futex_requeue p_waiters, 0, 4096, 2
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_waiters rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_waiters
    mov rbp, 0
    mov r12, 4096
    mov r13, 2
    futex_requeue rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_waiters rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    futex_requeue 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_waiters rb 256
```
