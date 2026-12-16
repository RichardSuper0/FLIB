# mbind

Syscall **237** · kernel `sys_mbind` · source [`srcs/237.inc`](../../../srcs/237.inc)

```text
mbind start, len, mode, nmask, maxnode, flags
```

Sets the NUMA memory policy of a memory range.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `start` | `rdi` | value | `unsigned long` |
| `len` | `rsi` | value | `unsigned long` |
| `mode` | `rdx` | value | `unsigned long` |
| `nmask` | `r10` | pointer | `const unsigned long *` |
| `maxnode` | `r8` | value | `unsigned long` |
| `flags` | `r9` | value | `unsigned` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mbind 1, 64, 644o, p_nmask, -1, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_nmask rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, 64
    mov r12, 644o
    mov r13, p_nmask
    mov r14, -1
    mov r15, 0
    mbind rbx, rbp, r12, r13, r14, r15
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_nmask rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mbind 0, 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_nmask rb 256
```
