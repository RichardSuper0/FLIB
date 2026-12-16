# getpeername

Syscall **52** · kernel `sys_getpeername` · source [`srcs/52.inc`](../../../srcs/52.inc)

```text
getpeername fd, addr, addrlen
```

Gets the peer address.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | socket |
| `addr` | `rsi` | pointer | address buffer |
| `addrlen` | `rdx` | pointer | in/out size |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    getpeername 3, p_addr, p_addrlen
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_addr rb 256
p_addrlen rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 3
    mov rbp, p_addr
    mov r12, p_addrlen
    getpeername rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_addr rb 256
p_addrlen rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    getpeername 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_addr rb 256
p_addrlen rb 256
```
