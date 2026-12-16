# io_pgetevents

Syscall **333** · kernel `sys_io_pgetevents` · source [`srcs/333.inc`](../../../srcs/333.inc)

```text
io_pgetevents ctx_id, min_nr, nr, events, timeout, sig
```

Reads asynchronous I/O events with a signal mask.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `ctx_id` | `rdi` | value | `aio_context_t` |
| `min_nr` | `rsi` | value | `long` |
| `nr` | `rdx` | value | `long` |
| `events` | `r10` | pointer | `struct io_event *` |
| `timeout` | `r8` | pointer | `struct __kernel_timespec *` |
| `sig` | `r9` | pointer | `const struct __aio_sigset *` |

**Returns:** `rax` = number of items or bytes, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    io_pgetevents 1, 64, 4096, p_events, p_timeout, p_sig
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_events rb 256
p_timeout rb 256
p_sig rb 256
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
    mov r15, p_sig
    io_pgetevents rbx, rbp, r12, r13, r14, r15
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_events rb 256
p_timeout rb 256
p_sig rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    io_pgetevents 0, 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_events rb 256
p_timeout rb 256
p_sig rb 256
```
