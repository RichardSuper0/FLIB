# select

Syscall **23** · kernel `sys_select` · source [`srcs/23.inc`](../../../srcs/23.inc)

```text
select nfds, readfds, writefds, exceptfds, timeout
```

Synchronous I/O multiplexing.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `nfds` | `rdi` | value | highest descriptor + 1 |
| `readfds` | `rsi` | pointer | read set |
| `writefds` | `rdx` | pointer | write set |
| `exceptfds` | `r10` | pointer | except set |
| `timeout` | `r8` | pointer | `struct timeval`, `0` = infinite |

**Returns:** `rax` = number of bytes, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    select 2, p_readfds, p_writefds, p_exceptfds, p_timeout
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_readfds rb 256
p_writefds rb 256
p_exceptfds rb 256
p_timeout rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 2
    mov rbp, p_readfds
    mov r12, p_writefds
    mov r13, p_exceptfds
    mov r14, p_timeout
    select rbx, rbp, r12, r13, r14
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_readfds rb 256
p_writefds rb 256
p_exceptfds rb 256
p_timeout rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    select 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_readfds rb 256
p_writefds rb 256
p_exceptfds rb 256
p_timeout rb 256
```
