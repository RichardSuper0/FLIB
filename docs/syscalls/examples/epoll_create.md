# epoll_create

Syscall **213** · kernel `sys_epoll_create` · source [`srcs/213.inc`](../../../srcs/213.inc)

```text
epoll_create size
```

Creates an epoll instance.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `size` | `rdi` | value | ignored hint, must be above `0` |

**Returns:** `rax` = new file descriptor, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    epoll_create 64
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
    mov rbx, 64
    epoll_create rbx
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
    epoll_create 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
