# timerfd_settime

Syscall **286** · kernel `sys_timerfd_settime` · source [`srcs/286.inc`](../../../srcs/286.inc)

```text
timerfd_settime ufd, flags, utmr, otmr
```

Arms or disarms a timer descriptor.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `ufd` | `rdi` | value | `int` |
| `flags` | `rsi` | value | `int` |
| `utmr` | `rdx` | pointer | `const struct __kernel_itimerspec *` |
| `otmr` | `r10` | pointer | `struct __kernel_itimerspec *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    timerfd_settime 1, 0, p_utmr, p_otmr
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_utmr rb 256
p_otmr rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, 0
    mov r12, p_utmr
    mov r13, p_otmr
    timerfd_settime rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_utmr rb 256
p_otmr rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    timerfd_settime 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_utmr rb 256
p_otmr rb 256
```
