# ioperm

Syscall **173** · kernel `sys_ioperm` · source [`srcs/173.inc`](../../../srcs/173.inc)

```text
ioperm frm, num, onoff
```

Sets I/O port permissions.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `frm` | `rdi` | value | `unsigned long` |
| `num` | `rsi` | value | `unsigned long` |
| `onoff` | `rdx` | value | `int` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    ioperm 1, 64, 4096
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
    ioperm rbx, rbp, r12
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
    ioperm 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
