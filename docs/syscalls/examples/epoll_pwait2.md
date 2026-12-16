# epoll_pwait2

Syscall **441** · kernel `sys_epoll_pwait2` · source [`srcs/441.inc`](../../../srcs/441.inc)

```text
epoll_pwait2 epfd, events, maxevents, timeout, sigmask, sigsetsize
```

Waits for epoll events with a nanosecond timeout and signal mask.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `epfd` | `rdi` | value | `int` |
| `events` | `rsi` | pointer | `struct epoll_event *` |
| `maxevents` | `rdx` | value | `int` |
| `timeout` | `r10` | pointer | `const struct __kernel_timespec *` |
| `sigmask` | `r8` | pointer | `const sigset_t *` |
| `sigsetsize` | `r9` | value | `size_t` |

**Returns:** `rax` = result, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    epoll_pwait2 1, p_events, 4096, p_timeout, p_sigmask, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_events rb 256
p_timeout rb 256
p_sigmask rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, p_events
    mov r12, 4096
    mov r13, p_timeout
    mov r14, p_sigmask
    mov r15, 0
    epoll_pwait2 rbx, rbp, r12, r13, r14, r15
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_events rb 256
p_timeout rb 256
p_sigmask rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    epoll_pwait2 0, 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_events rb 256
p_timeout rb 256
p_sigmask rb 256
```
