# timerfd_gettime

Syscall **287** · kernel `sys_timerfd_gettime` · source [`srcs/287.inc`](../../../srcs/287.inc)

```text
timerfd_gettime ufd, otmr
```

Gets the time left on a timer descriptor.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `ufd` | `rdi` | value | `int` |
| `otmr` | `rsi` | pointer | `struct __kernel_itimerspec *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    timerfd_gettime 1, p_otmr
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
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
    mov rbp, p_otmr
    timerfd_gettime rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_otmr rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    timerfd_gettime 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_otmr rb 256
```
