# pipe

Syscall **22** · kernel `sys_pipe` · source [`srcs/22.inc`](../../../srcs/22.inc)

```text
pipe fds
```

Creates a pipe.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fds` | `rdi` | pointer | two 32-bit descriptors: read end, write end |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    pipe p_fds
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_fds rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_fds
    pipe rbx
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_fds rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    pipe 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_fds rb 256
```
