# socket

Syscall **41** · kernel `sys_socket` · source [`srcs/41.inc`](../../../srcs/41.inc)

```text
socket family, type, protocol
```

Creates a socket.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `family` | `rdi` | value | `2` AF_INET, `10` AF_INET6, `1` AF_UNIX |
| `type` | `rsi` | value | `1` STREAM, `2` DGRAM (OR `SOCK_*` flags) |
| `protocol` | `rdx` | value | protocol, `0` = default |

**Returns:** `rax` = new file descriptor, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    socket 1, 64, 4096
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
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
    socket rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    socket 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
