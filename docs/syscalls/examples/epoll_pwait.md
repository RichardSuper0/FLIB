# epoll_pwait

Syscall **281** · kernel `sys_epoll_pwait` · source [`srcs/281.inc`](../../../srcs/281.inc)

```text
epoll_pwait epfd, events, maxevents, timeout, sigmask, sigsetsize
```

`epoll_wait` with a signal mask.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `epfd` | `rdi` | value | epoll descriptor |
| `events` | `rsi` | pointer | `struct epoll_event` array |
| `maxevents` | `rdx` | value | array size |
| `timeout` | `r10` | value | milliseconds |
| `sigmask` | `r8` | pointer | signal mask, `0` = none |
| `sigsetsize` | `r9` | value | always `8` |

**Returns:** `rax` = number of bytes, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    epoll_pwait 1, p_events, 4096, 2, p_sigmask, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_events rb 256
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
    mov r13, 2
    mov r14, p_sigmask
    mov r15, 0
    epoll_pwait rbx, rbp, r12, r13, r14, r15
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_events rb 256
p_sigmask rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    epoll_pwait 0, 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_events rb 256
p_sigmask rb 256
```
