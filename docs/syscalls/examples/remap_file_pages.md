# remap_file_pages

Syscall **216** · kernel `sys_remap_file_pages` · source [`srcs/216.inc`](../../../srcs/216.inc)

```text
remap_file_pages start, size, prot, pgoff, flags
```

Creates a nonlinear file mapping (deprecated).

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `start` | `rdi` | value | `unsigned long` |
| `size` | `rsi` | value | `unsigned long` |
| `prot` | `rdx` | value | `unsigned long` |
| `pgoff` | `r10` | value | `unsigned long` |
| `flags` | `r8` | value | `unsigned long` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    remap_file_pages 1, 64, 3, 2, 0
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
    mov rbx, 1
    mov rbp, 64
    mov r12, 3
    mov r13, 2
    mov r14, 0
    remap_file_pages rbx, rbp, r12, r13, r14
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
    remap_file_pages 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
