# nanosleep

Syscall **35** · kernel `sys_nanosleep` · source [`srcs/35.inc`](../../../srcs/35.inc)

```text
nanosleep req, rem
```

Sleeps with nanosecond resolution.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `req` | `rdi` | pointer | `struct timespec` to sleep |
| `rem` | `rsi` | pointer | remaining time, `0` = none |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    nanosleep p_req, p_rem
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_req rb 256
p_rem rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_req
    mov rbp, p_rem
    nanosleep rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_req rb 256
p_rem rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    nanosleep 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_req rb 256
p_rem rb 256
```
