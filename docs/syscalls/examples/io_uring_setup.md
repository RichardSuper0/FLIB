# io_uring_setup

Syscall **425** · kernel `sys_io_uring_setup` · source [`srcs/425.inc`](../../../srcs/425.inc)

```text
io_uring_setup entries, params
```

Creates an io_uring instance.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `entries` | `rdi` | value | queue size |
| `params` | `rsi` | pointer | `struct io_uring_params` |

**Returns:** `rax` = new file descriptor, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    io_uring_setup 1, p_params
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_params rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, p_params
    io_uring_setup rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_params rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    io_uring_setup 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_params rb 256
```
