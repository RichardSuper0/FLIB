# sendto

Syscall **44** · kernel `sys_sendto` · source [`srcs/44.inc`](../../../srcs/44.inc)

```text
sendto fd, buf, len, flags, addr, addrlen
```

Sends a message on a socket.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | socket |
| `buf` | `rsi` | pointer | data |
| `len` | `rdx` | value | length |
| `flags` | `r10` | value | `MSG_*` |
| `addr` | `r8` | pointer | destination, `0` = connected |
| `addrlen` | `r9` | value | size of the address |

**Returns:** `rax` = number of bytes, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    sendto 3, p_buf, 64, 0, p_addr, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_buf rb 256
p_addr rb 256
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
    mov r15, 0
    sendto rbx, rbp, r12, r13, r14, r15
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_buf rb 256
p_addr rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    sendto 0, 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_buf rb 256
p_addr rb 256
```
