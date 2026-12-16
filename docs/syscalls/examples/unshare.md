# unshare

Syscall **272** · kernel `sys_unshare` · source [`srcs/272.inc`](../../../srcs/272.inc)

```text
unshare unshare_flags
```

Disassociates parts of the process execution context.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `unshare_flags` | `rdi` | value | `unsigned long` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    unshare 1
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
    unshare rbx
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
    unshare 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
