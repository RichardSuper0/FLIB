# inotify_init1

Syscall **294** · kernel `sys_inotify_init1` · source [`srcs/294.inc`](../../../srcs/294.inc)

```text
inotify_init1 flags
```

Creates an inotify instance with flags.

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
    inotify_init1 0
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
    inotify_init1 rbx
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
    inotify_init1 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
