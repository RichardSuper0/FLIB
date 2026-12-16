# tee

Syscall **276** · kernel `sys_tee` · source [`srcs/276.inc`](../../../srcs/276.inc)

```text
tee fdin, fdout, len, flags
```

Duplicates pipe content without consuming it.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fdin` | `rdi` | value | `int` |
| `fdout` | `rsi` | value | `int` |
| `len` | `rdx` | value | `size_t` |
| `flags` | `r10` | value | `unsigned int` |

**Returns:** `rax` = number of items or bytes, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    tee 1, 64, 64, 0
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
    mov r12, 64
    mov r13, 0
    tee rbx, rbp, r12, r13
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
    tee 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
