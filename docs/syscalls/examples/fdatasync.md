# fdatasync

Syscall **75** · kernel `sys_fdatasync` · source [`srcs/75.inc`](../../../srcs/75.inc)

```text
fdatasync fd
```

Flushes file data to storage.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | file descriptor |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    fdatasync 3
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
    fdatasync rbx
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
    fdatasync 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
