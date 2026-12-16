# socketpair

Syscall **53** · kernel `sys_socketpair` · source [`srcs/53.inc`](../../../srcs/53.inc)

```text
socketpair family, type, protocol, sv
```

Creates a pair of connected sockets.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `family` | `rdi` | value | domain, usually `1` AF_UNIX |
| `type` | `rsi` | value | socket type |
| `protocol` | `rdx` | value | protocol |
| `sv` | `r10` | pointer | two 32-bit descriptors |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    socketpair 1, 64, 4096, p_sv
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_sv rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, 64
    mov r12, 4096
    mov r13, p_sv
    socketpair rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_sv rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    socketpair 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_sv rb 256
```
