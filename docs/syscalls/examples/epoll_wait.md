# epoll_wait

Syscall **232** · kernel `sys_epoll_wait` · source [`srcs/232.inc`](../../../srcs/232.inc)

```text
epoll_wait epfd, events, maxevents, timeout
```

Waits for epoll events.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `epfd` | `rdi` | value | epoll descriptor |
| `events` | `rsi` | pointer | `struct epoll_event` array |
| `maxevents` | `rdx` | value | array size |
| `timeout` | `r10` | value | milliseconds, `-1` = infinite |

**Returns:** `rax` = number of bytes, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    epoll_wait 1, p_events, 4096, 2
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_events rb 256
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
    epoll_wait rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_events rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    epoll_wait 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_events rb 256
```
