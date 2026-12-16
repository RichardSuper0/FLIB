# modify_ldt

Syscall **154** · kernel `sys_modify_ldt` · source [`srcs/154.inc`](../../../srcs/154.inc)

```text
modify_ldt func, uptr, bytecount
```

Reads or writes the local descriptor table.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `func` | `rdi` | value | `int` |
| `uptr` | `rsi` | pointer | `void *` |
| `bytecount` | `rdx` | value | `unsigned long` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    modify_ldt 1, p_uptr, 4096
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_uptr rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, p_uptr
    mov r12, 4096
    modify_ldt rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_uptr rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    modify_ldt 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_uptr rb 256
```
