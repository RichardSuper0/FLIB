# fsmount

Syscall **432** · kernel `sys_fsmount` · source [`srcs/432.inc`](../../../srcs/432.inc)

```text
fsmount fs_fd, flags, ms_flags
```

Creates a mount from a filesystem context.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fs_fd` | `rdi` | value | `int` |
| `flags` | `rsi` | value | `unsigned int` |
| `ms_flags` | `rdx` | value | `unsigned int` |

**Returns:** `rax` = new file descriptor, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    fsmount 1, 0, 4096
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
    mov rbp, 0
    mov r12, 4096
    fsmount rbx, rbp, r12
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
    fsmount 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
