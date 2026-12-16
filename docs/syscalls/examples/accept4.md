# accept4

Syscall **288** · kernel `sys_accept4` · source [`srcs/288.inc`](../../../srcs/288.inc)

```text
accept4 fd, addr, addrlen, flags
```

Accepts a connection with flags.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | listening socket |
| `addr` | `rsi` | pointer | peer address, `0` = ignore |
| `addrlen` | `rdx` | pointer | in/out size, `0` = ignore |
| `flags` | `r10` | value | `800h` NONBLOCK, `80000h` CLOEXEC |

**Returns:** `rax` = new file descriptor, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    accept4 3, p_addr, p_addrlen, 0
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
    mov r13, 0
    accept4 rbx, rbp, r12, r13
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
    accept4 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_addr rb 256
p_addrlen rb 256
```
