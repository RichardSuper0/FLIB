# splice

Syscall **275** · kernel `sys_splice` · source [`srcs/275.inc`](../../../srcs/275.inc)

```text
splice fd_in, off_in, fd_out, off_out, len, flags
```

Moves data between a pipe and a descriptor.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fd_in` | `rdi` | value | `int` |
| `off_in` | `rsi` | pointer | `loff_t *` |
| `fd_out` | `rdx` | value | `int` |
| `off_out` | `r10` | pointer | `loff_t *` |
| `len` | `r8` | value | `size_t` |
| `flags` | `r9` | value | `unsigned int` |

**Returns:** `rax` = number of items or bytes, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    splice 1, p_off_in, 4096, p_off_out, 64, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_off_in rb 256
p_off_out rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, p_off_in
    mov r12, 4096
    mov r13, p_off_out
    mov r14, 64
    mov r15, 0
    splice rbx, rbp, r12, r13, r14, r15
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_off_in rb 256
p_off_out rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    splice 0, 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_off_in rb 256
p_off_out rb 256
```
