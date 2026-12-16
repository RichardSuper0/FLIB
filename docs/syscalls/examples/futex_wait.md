# futex_wait

Syscall **455** · kernel `sys_futex_wait` · source [`srcs/455.inc`](../../../srcs/455.inc)

```text
futex_wait uaddr, val, mask, flags, timespec, clockid
```

Waits on a futex.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `uaddr` | `rdi` | pointer | `void *` |
| `val` | `rsi` | value | `unsigned long` |
| `mask` | `rdx` | value | `unsigned long` |
| `flags` | `r10` | value | `unsigned int` |
| `timespec` | `r8` | pointer | `struct __kernel_timespec *` |
| `clockid` | `r9` | value | `clockid_t` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    futex_wait p_uaddr, 64, 4096, 0, p_timespec, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_uaddr rb 256
p_timespec rb 256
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
    mov r14, p_timespec
    mov r15, 0
    futex_wait rbx, rbp, r12, r13, r14, r15
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_uaddr rb 256
p_timespec rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    futex_wait 0, 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_uaddr rb 256
p_timespec rb 256
```
