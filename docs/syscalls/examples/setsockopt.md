# setsockopt

Syscall **54** · kernel `sys_setsockopt` · source [`srcs/54.inc`](../../../srcs/54.inc)

```text
setsockopt fd, level, optname, optval, optlen
```

Sets a socket option.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | socket |
| `level` | `rsi` | value | `1` SOL_SOCKET, `6` IPPROTO_TCP |
| `optname` | `rdx` | value | option |
| `optval` | `r10` | pointer | value |
| `optlen` | `r8` | value | size of the value |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    setsockopt 3, 64, 4096, p_optval, -1
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_optval rb 256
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
    mov r14, -1
    setsockopt rbx, rbp, r12, r13, r14
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_optval rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    setsockopt 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_optval rb 256
```
