# msync

Syscall **26** · kernel `sys_msync` · source [`srcs/26.inc`](../../../srcs/26.inc)

```text
msync addr, length, flags
```

Synchronizes a mapping with its file.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `addr` | `rdi` | pointer | address |
| `length` | `rsi` | value | length |
| `flags` | `rdx` | value | `1` ASYNC, `2` INVALIDATE, `4` SYNC |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    msync p_addr, 4096, 0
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
    mov r12, 0
    msync rbx, rbp, r12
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
    msync 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_addr rb 256
```
