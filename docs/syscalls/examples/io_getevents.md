# io_getevents

Syscall **208** · kernel `sys_io_getevents` · source [`srcs/208.inc`](../../../srcs/208.inc)

```text
io_getevents ctx_id, min_nr, nr, events, timeout
```

Reads asynchronous I/O completion events.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `ctx_id` | `rdi` | value | `aio_context_t` |
| `min_nr` | `rsi` | value | `long` |
| `nr` | `rdx` | value | `long` |
| `events` | `r10` | pointer | `struct io_event *` |
| `timeout` | `r8` | pointer | `struct __kernel_timespec *` |

**Returns:** `rax` = number of items or bytes, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    io_getevents 1, 64, 4096, p_events, p_timeout
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_events rb 256
p_timeout rb 256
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
    mov r12, 4096
    mov r13, p_events
    mov r14, p_timeout
    io_getevents rbx, rbp, r12, r13, r14
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_events rb 256
p_timeout rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    io_getevents 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_events rb 256
p_timeout rb 256
```
