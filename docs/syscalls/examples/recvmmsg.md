# recvmmsg

Syscall **299** · kernel `sys_recvmmsg` · source [`srcs/299.inc`](../../../srcs/299.inc)

```text
recvmmsg fd, msg, vlen, flags, timeout
```

Receives several messages from a socket.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | `int` |
| `msg` | `rsi` | pointer | `struct mmsghdr *` |
| `vlen` | `rdx` | value | `unsigned int` |
| `flags` | `r10` | value | `unsigned` |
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
    recvmmsg 3, p_msg, 4096, 0, p_timeout
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_msg rb 256
p_timeout rb 256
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
    mov r14, p_timeout
    recvmmsg rbx, rbp, r12, r13, r14
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_msg rb 256
p_timeout rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    recvmmsg 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_msg rb 256
p_timeout rb 256
```
