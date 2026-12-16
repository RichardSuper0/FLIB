# io_submit

Syscall **209** · kernel `sys_io_submit` · source [`srcs/209.inc`](../../../srcs/209.inc)

```text
io_submit ctx_id, nr, iocbpp
```

Submits asynchronous I/O requests.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `ctx_id` | `rdi` | value | `aio_context_t` |
| `nr` | `rsi` | value | `long` |
| `iocbpp` | `rdx` | pointer | `struct iocb * *` |

**Returns:** `rax` = number of items or bytes, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    io_submit 1, 64, p_iocbpp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_iocbpp rb 256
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
    mov r12, p_iocbpp
    io_submit rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_iocbpp rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    io_submit 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_iocbpp rb 256
```
