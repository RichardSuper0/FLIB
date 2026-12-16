# open_by_handle_at

Syscall **304** · kernel `sys_open_by_handle_at` · source [`srcs/304.inc`](../../../srcs/304.inc)

```text
open_by_handle_at mountdirfd, handle, flags
```

Opens a file from a file handle.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `mountdirfd` | `rdi` | value | `int` |
| `handle` | `rsi` | pointer | `struct file_handle *` |
| `flags` | `rdx` | value | `int` |

**Returns:** `rax` = new file descriptor, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    open_by_handle_at 1, p_handle, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_handle rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, p_handle
    mov r12, 0
    open_by_handle_at rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_handle rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    open_by_handle_at 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_handle rb 256
```
