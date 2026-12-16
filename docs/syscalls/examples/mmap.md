# mmap

Syscall **9** · kernel `sys_mmap` · source [`srcs/9.inc`](../../../srcs/9.inc)

```text
mmap addr, length, prot, flags, fd, offset
```

Maps memory.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `addr` | `rdi` | pointer | hint address, `0` = kernel chooses |
| `length` | `rsi` | value | length in bytes |
| `prot` | `rdx` | value | `PROT_*` (`1` R, `2` W, `4` X) |
| `flags` | `r10` | value | `MAP_*` (`1` SHARED, `2` PRIVATE, `20h` ANONYMOUS) |
| `fd` | `r8` | value | file descriptor, `-1` for anonymous |
| `offset` | `r9` | value | file offset |

**Returns:** `rax` = mapped address, or `-errno` (value above `-4096`).

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mmap p_addr, 4096, 3, 0, 3, 0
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
    mov r12, 3
    mov r13, 0
    mov r14, 3
    mov r15, 0
    mmap rbx, rbp, r12, r13, r14, r15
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
    mmap 0, 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_addr rb 256
```
