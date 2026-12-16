# epoll_ctl

Syscall **233** · kernel `sys_epoll_ctl` · source [`srcs/233.inc`](../../../srcs/233.inc)

```text
epoll_ctl epfd, op, fd, event
```

Controls an epoll instance.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `epfd` | `rdi` | value | epoll descriptor |
| `op` | `rsi` | value | `1` ADD, `2` DEL, `3` MOD |
| `fd` | `rdx` | value | target descriptor |
| `event` | `r10` | pointer | `struct epoll_event` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    epoll_ctl 1, 64, 3, p_event
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_event rb 256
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
    mov r12, 3
    mov r13, p_event
    epoll_ctl rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_event rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    epoll_ctl 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_event rb 256
```
