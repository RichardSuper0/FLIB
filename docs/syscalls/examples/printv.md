# printv

Syscall **20** · kernel `sys_writev` · source [`srcs/20.inc`](../../../srcs/20.inc)

```text
printv fd, msg1, len1
```

Vectored write. Pushes one iovec per msg, len pair on the stack, in the given order.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | file descriptor |
| `msg1` | `rsi` | pointer | source buffers on the stack iovec |
| `len1` | `rdx` | value | lengths |

**Returns:** `rax` = number of bytes written, or `-errno`.

## Examples

### 1. Two buffers

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    printv 1, msg, msg_len, buf, 16
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_msg1 rb 256
```

### 2. Register descriptor, three buffers

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    printv rbx, msg, msg_len, msg, msg_len, buf, 8
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_msg1 rb 256
```

### 3. Save and restore rsp in a loop

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbp, rsp
    printv 1, msg, msg_len, msg, msg_len
    mov rsp, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_msg1 rb 256
```
