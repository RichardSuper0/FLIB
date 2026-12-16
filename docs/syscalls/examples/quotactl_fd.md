# quotactl_fd

Syscall **443** · kernel `sys_quotactl_fd` · source [`srcs/443.inc`](../../../srcs/443.inc)

```text
quotactl_fd fd, cmd, id, addr
```

Manipulates disk quotas by descriptor.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | `unsigned int` |
| `cmd` | `rsi` | value | `unsigned int` |
| `id` | `rdx` | value | `qid_t` |
| `addr` | `r10` | pointer | `void *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    quotactl_fd 3, 0, 4096, p_addr
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_addr rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 3
    mov rbp, 0
    mov r12, 4096
    mov r13, p_addr
    quotactl_fd rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_addr rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    quotactl_fd 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_addr rb 256
```
