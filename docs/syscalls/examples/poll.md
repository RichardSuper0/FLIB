# poll

Syscall **7** · kernel `sys_poll` · source [`srcs/7.inc`](../../../srcs/7.inc)

```text
poll fds, nfds, timeout
```

Waits for events on file descriptors.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fds` | `rdi` | pointer | array of `struct pollfd` |
| `nfds` | `rsi` | value | number of entries |
| `timeout` | `rdx` | value | milliseconds, `-1` = infinite |

**Returns:** `rax` = number of bytes, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    poll p_fds, 2, 4096
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_fds rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_fds
    mov rbp, 2
    mov r12, 4096
    poll rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_fds rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    poll 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_fds rb 256
```
