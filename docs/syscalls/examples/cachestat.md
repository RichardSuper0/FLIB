# cachestat

Syscall **451** · kernel `sys_cachestat` · source [`srcs/451.inc`](../../../srcs/451.inc)

```text
cachestat fd, cstat_range, cstat, flags
```

Gets page cache statistics of a file range.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | `unsigned int` |
| `cstat_range` | `rsi` | pointer | `struct cachestat_range *` |
| `cstat` | `rdx` | pointer | `struct cachestat *` |
| `flags` | `r10` | value | `unsigned int` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    cachestat 3, p_cstat_range, p_cstat, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_cstat_range rb 256
p_cstat rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 3
    mov rbp, p_cstat_range
    mov r12, p_cstat
    mov r13, 0
    cachestat rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_cstat_range rb 256
p_cstat rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    cachestat 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_cstat_range rb 256
p_cstat rb 256
```
