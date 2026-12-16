# copy_file_range

Syscall **326** · kernel `sys_copy_file_range` · source [`srcs/326.inc`](../../../srcs/326.inc)

```text
copy_file_range fd_in, off_in, fd_out, off_out, len, flags
```

Copies data between files inside the kernel.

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
    copy_file_range 1, p_off_in, 4096, p_off_out, 64, 0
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
    copy_file_range rbx, rbp, r12, r13, r14, r15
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
    copy_file_range 0, 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_off_in rb 256
p_off_out rb 256
```
