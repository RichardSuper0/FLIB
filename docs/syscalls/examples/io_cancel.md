# io_cancel

Syscall **210** · kernel `sys_io_cancel` · source [`srcs/210.inc`](../../../srcs/210.inc)

```text
io_cancel ctx_id, iocb, result
```

Cancels an asynchronous I/O request.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `ctx_id` | `rdi` | value | `aio_context_t` |
| `iocb` | `rsi` | pointer | `struct iocb *` |
| `result` | `rdx` | pointer | `struct io_event *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    io_cancel 1, p_iocb, p_result
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_iocb rb 256
p_result rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, p_iocb
    mov r12, p_result
    io_cancel rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_iocb rb 256
p_result rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    io_cancel 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_iocb rb 256
p_result rb 256
```
