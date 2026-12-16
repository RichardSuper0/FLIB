# mincore

Syscall **27** · kernel `sys_mincore` · source [`srcs/27.inc`](../../../srcs/27.inc)

```text
mincore addr, length, vec
```

Reports which pages are resident.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `addr` | `rdi` | pointer | page-aligned address |
| `length` | `rsi` | value | length |
| `vec` | `rdx` | pointer | one byte per page |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mincore p_addr, 4096, p_vec
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_addr rb 256
p_vec rb 256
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
    mov r12, p_vec
    mincore rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_addr rb 256
p_vec rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mincore 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_addr rb 256
p_vec rb 256
```
