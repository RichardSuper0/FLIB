# get_mempolicy

Syscall **239** · kernel `sys_get_mempolicy` · source [`srcs/239.inc`](../../../srcs/239.inc)

```text
get_mempolicy policy, nmask, maxnode, addr, flags
```

Gets the NUMA memory policy.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `policy` | `rdi` | pointer | `int *` |
| `nmask` | `rsi` | pointer | `unsigned long *` |
| `maxnode` | `rdx` | value | `unsigned long` |
| `addr` | `r10` | value | `unsigned long` |
| `flags` | `r8` | value | `unsigned long` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    get_mempolicy p_policy, p_nmask, 4096, 2, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_policy rb 256
p_nmask rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_policy
    mov rbp, p_nmask
    mov r12, 4096
    mov r13, 2
    mov r14, 0
    get_mempolicy rbx, rbp, r12, r13, r14
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_policy rb 256
p_nmask rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    get_mempolicy 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_policy rb 256
p_nmask rb 256
```
