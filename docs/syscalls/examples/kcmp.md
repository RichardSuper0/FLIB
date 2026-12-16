# kcmp

Syscall **312** · kernel `sys_kcmp` · source [`srcs/312.inc`](../../../srcs/312.inc)

```text
kcmp pid1, pid2, typ, idx1, idx2
```

Compares two processes for shared kernel resources.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `pid1` | `rdi` | value | `pid_t` |
| `pid2` | `rsi` | value | `pid_t` |
| `typ` | `rdx` | value | `int` |
| `idx1` | `r10` | value | `unsigned long` |
| `idx2` | `r8` | value | `unsigned long` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    kcmp 1, 64, 4096, 2, -1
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
    mov r12, 4096
    mov r13, 2
    mov r14, -1
    kcmp rbx, rbp, r12, r13, r14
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
    kcmp 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
