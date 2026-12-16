# getsockopt

Syscall **55** · kernel `sys_getsockopt` · source [`srcs/55.inc`](../../../srcs/55.inc)

```text
getsockopt fd, level, optname, optval, optlen
```

Gets a socket option.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | socket |
| `level` | `rsi` | value | level |
| `optname` | `rdx` | value | option |
| `optval` | `r10` | pointer | value buffer |
| `optlen` | `r8` | pointer | in/out size |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    getsockopt 3, 64, 4096, p_optval, p_optlen
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_optval rb 256
p_optlen rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 3
    mov rbp, 64
    mov r12, 4096
    mov r13, p_optval
    mov r14, p_optlen
    getsockopt rbx, rbp, r12, r13, r14
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_optval rb 256
p_optlen rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    getsockopt 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_optval rb 256
p_optlen rb 256
```
