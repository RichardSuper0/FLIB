# readv

Syscall **19** · kernel `sys_readv` · source [`srcs/19.inc`](../../../srcs/19.inc)

```text
readv fd, buf1, len1
```

Vectored read. Pushes one iovec per buf, len pair on the stack, in the given order.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | file descriptor |
| `buf1` | `rsi` | pointer | destination buffers on the stack iovec |
| `len1` | `rdx` | value | lengths |

**Returns:** `rax` = number of bytes read, or `-errno`.

## Examples

### 1. Two buffers

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    readv 1, msg, msg_len, buf, 16
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_buf1 rb 256
```

### 2. Register descriptor, three buffers

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    readv rbx, msg, msg_len, msg, msg_len, buf, 8
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_buf1 rb 256
```

### 3. Save and restore rsp in a loop

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbp, rsp
    readv 1, msg, msg_len, msg, msg_len
    mov rsp, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_buf1 rb 256
```
