# statx

Syscall **332** · kernel `sys_statx` · source [`srcs/332.inc`](../../../srcs/332.inc)

```text
statx dfd, file, flags, mask, buffer
```

Gets extended file status.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `dfd` | `rdi` | value | directory descriptor |
| `file` | `rsi` | pointer | path |
| `flags` | `rdx` | value | `AT_*` flags |
| `mask` | `r10` | value | `STATX_*` mask, `7FFh` = basic stats |
| `buffer` | `r8` | pointer | `struct statx` (256 bytes) |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    statx -100, p_file, 0, 2, p_buffer
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_file db '/tmp/flib_example', 0
p_buffer rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, -100
    mov rbp, p_file
    mov r12, 0
    mov r13, 2
    mov r14, p_buffer
    statx rbx, rbp, r12, r13, r14
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_file db '/tmp/flib_example', 0
p_buffer rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    statx 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_file db '/tmp/flib_example', 0
p_buffer rb 256
```
