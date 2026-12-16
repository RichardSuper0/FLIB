# close_range

Syscall **436** · kernel `sys_close_range` · source [`srcs/436.inc`](../../../srcs/436.inc)

```text
close_range fd, max_fd, flags
```

Closes a range of descriptors.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | `unsigned int` |
| `max_fd` | `rsi` | value | `unsigned int` |
| `flags` | `rdx` | value | `unsigned int` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    close_range 3, 64, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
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
    mov r12, 0
    close_range rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    close_range 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
