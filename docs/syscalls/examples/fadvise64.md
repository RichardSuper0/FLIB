# fadvise64

Syscall **221** · kernel `sys_fadvise64` · source [`srcs/221.inc`](../../../srcs/221.inc)

```text
fadvise64 fd, offset, len, advice
```

Gives advice about file access patterns.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | `int` |
| `offset` | `rsi` | value | `loff_t` |
| `len` | `rdx` | value | `size_t` |
| `advice` | `r10` | value | `int` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    fadvise64 3, 0, 64, 2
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
    mov rbp, 0
    mov r12, 64
    mov r13, 2
    fadvise64 rbx, rbp, r12, r13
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
    fadvise64 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
