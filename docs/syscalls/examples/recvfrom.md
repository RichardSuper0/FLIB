# recvfrom

Syscall **45** · kernel `sys_recvfrom` · source [`srcs/45.inc`](../../../srcs/45.inc)

```text
recvfrom fd, buf, len, flags, addr, addrlen
```

Receives a message from a socket.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | socket |
| `buf` | `rsi` | pointer | destination |
| `len` | `rdx` | value | length |
| `flags` | `r10` | value | `MSG_*` |
| `addr` | `r8` | pointer | source address, `0` = ignore |
| `addrlen` | `r9` | pointer | in/out size, `0` = ignore |

**Returns:** `rax` = number of bytes, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    recvfrom 3, p_buf, 64, 0, p_addr, p_addrlen
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_buf rb 256
p_addr rb 256
p_addrlen rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 3
    mov rbp, p_buf
    mov r12, 64
    mov r13, 0
    mov r14, p_addr
    mov r15, p_addrlen
    recvfrom rbx, rbp, r12, r13, r14, r15
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_buf rb 256
p_addr rb 256
p_addrlen rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    recvfrom 0, 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_buf rb 256
p_addr rb 256
p_addrlen rb 256
```
