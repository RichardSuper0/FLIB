# io_uring_register

Syscall **427** · kernel `sys_io_uring_register` · source [`srcs/427.inc`](../../../srcs/427.inc)

```text
io_uring_register fd, opcode, arg, nr_args
```

Registers resources with io_uring.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | ring descriptor |
| `opcode` | `rsi` | value | register opcode |
| `arg` | `rdx` | pointer | argument |
| `nr_args` | `r10` | value | number of entries |

**Returns:** `rax` = result, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    io_uring_register 3, 64, p_arg, 2
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_arg rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 3
    mov rbp, 64
    mov r12, p_arg
    mov r13, 2
    io_uring_register rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_arg rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    io_uring_register 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_arg rb 256
```
