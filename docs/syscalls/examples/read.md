# read

Syscall **0** · kernel `sys_read` · source [`srcs/0.inc`](../../../srcs/0.inc)

```text
read fd, buf, len
```

Reads from a file descriptor. With extra buf, len pairs it switches to readv automatically.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | file descriptor |
| `buf` | `rsi` | pointer | destination buffer |
| `len` | `rdx` | value | bytes to read |

**Returns:** `rax` = number of bytes read (`0` = end of file), or `-errno`.

## Examples

### 1. Plain call

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    read 0, buf, 64
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_buf rb 256
```

### 2. Register file descriptor and length

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 0
    mov r12, 64
    read rbx, buf, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_buf rb 256
```

### 3. Vectored form (two buffers, automatic readv)

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    read 0, buf, 16, msg, 16
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_buf rb 256
```
