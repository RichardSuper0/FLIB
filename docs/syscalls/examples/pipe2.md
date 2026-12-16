# pipe2

Syscall **293** · kernel `sys_pipe2` · source [`srcs/293.inc`](../../../srcs/293.inc)

```text
pipe2 fds, flags
```

Creates a pipe with flags.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fds` | `rdi` | pointer | two 32-bit descriptors |
| `flags` | `rsi` | value | `800h` NONBLOCK, `80000h` CLOEXEC |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    pipe2 p_fds, 0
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
    mov rbp, 0
    pipe2 rbx, rbp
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
    pipe2 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_fds rb 256
```
