# futex_waitv

Syscall **449** · kernel `sys_futex_waitv` · source [`srcs/449.inc`](../../../srcs/449.inc)

```text
futex_waitv waiters, nr_futexes, flags, timeout, clockid
```

Waits on several futexes.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `waiters` | `rdi` | pointer | `struct futex_waitv *` |
| `nr_futexes` | `rsi` | value | `unsigned int` |
| `flags` | `rdx` | value | `unsigned int` |
| `timeout` | `r10` | pointer | `struct __kernel_timespec *` |
| `clockid` | `r8` | value | `clockid_t` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    futex_waitv p_waiters, 64, 0, p_timeout, -1
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_waiters rb 256
p_timeout rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_waiters
    mov rbp, 64
    mov r12, 0
    mov r13, p_timeout
    mov r14, -1
    futex_waitv rbx, rbp, r12, r13, r14
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_waiters rb 256
p_timeout rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    futex_waitv 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_waiters rb 256
p_timeout rb 256
```
