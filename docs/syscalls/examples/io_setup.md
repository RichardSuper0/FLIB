# io_setup

Syscall **206** · kernel `sys_io_setup` · source [`srcs/206.inc`](../../../srcs/206.inc)

```text
io_setup nr_reqs, ctx
```

Creates an asynchronous I/O context.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `nr_reqs` | `rdi` | value | `unsigned` |
| `ctx` | `rsi` | pointer | `aio_context_t *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    io_setup 1, p_ctx
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_ctx rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, p_ctx
    io_setup rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_ctx rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    io_setup 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_ctx rb 256
```
