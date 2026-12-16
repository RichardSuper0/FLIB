# userfaultfd

Syscall **323** · kernel `sys_userfaultfd` · source [`srcs/323.inc`](../../../srcs/323.inc)

```text
userfaultfd flags
```

Creates a descriptor for user-space page-fault handling.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `flags` | `rdi` | value | `int` |

**Returns:** `rax` = new file descriptor, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    userfaultfd 0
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
    mov rbx, 0
    userfaultfd rbx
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
    userfaultfd 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
