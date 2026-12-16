# accept

Syscall **43** · kernel `sys_accept` · source [`srcs/43.inc`](../../../srcs/43.inc)

```text
accept fd, addr, addrlen
```

Accepts a connection.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | listening socket |
| `addr` | `rsi` | pointer | peer address, `0` = ignore |
| `addrlen` | `rdx` | pointer | in/out size, `0` = ignore |

**Returns:** `rax` = new file descriptor, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    accept 3, p_addr, p_addrlen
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
    accept rbx, rbp, r12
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
    accept 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_addr rb 256
p_addrlen rb 256
```
