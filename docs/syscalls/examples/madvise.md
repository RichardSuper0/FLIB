# madvise

Syscall **28** · kernel `sys_madvise` · source [`srcs/28.inc`](../../../srcs/28.inc)

```text
madvise addr, length, advice
```

Gives advice about memory use.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `addr` | `rdi` | pointer | page-aligned address |
| `length` | `rsi` | value | length |
| `advice` | `rdx` | value | `MADV_*` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    madvise p_addr, 4096, 4096
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_addr rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_addr
    mov rbp, 4096
    mov r12, 4096
    madvise rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_addr rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    madvise 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_addr rb 256
```
