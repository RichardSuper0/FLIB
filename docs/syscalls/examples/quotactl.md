# quotactl

Syscall **179** · kernel `sys_quotactl` · source [`srcs/179.inc`](../../../srcs/179.inc)

```text
quotactl cmd, special, id, addr
```

Manipulates disk quotas.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `cmd` | `rdi` | value | `unsigned int` |
| `special` | `rsi` | pointer | `const char *` |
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
    quotactl 0, p_special, 4096, p_addr
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_special db '/tmp/flib_example', 0
p_addr rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 0
    mov rbp, p_special
    mov r12, 4096
    mov r13, p_addr
    quotactl rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_special db '/tmp/flib_example', 0
p_addr rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    quotactl 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_special db '/tmp/flib_example', 0
p_addr rb 256
```
