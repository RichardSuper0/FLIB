# sendmmsg

Syscall **307** · kernel `sys_sendmmsg` · source [`srcs/307.inc`](../../../srcs/307.inc)

```text
sendmmsg fd, msg, vlen, flags
```

Sends several messages on a socket.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | `int` |
| `msg` | `rsi` | pointer | `struct mmsghdr *` |
| `vlen` | `rdx` | value | `unsigned int` |
| `flags` | `r10` | value | `unsigned` |

**Returns:** `rax` = number of items or bytes, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    sendmmsg 3, p_msg, 4096, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_msg rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 3
    mov rbp, p_msg
    mov r12, 4096
    mov r13, 0
    sendmmsg rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_msg rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    sendmmsg 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_msg rb 256
```
