# set_mempolicy_home_node

Syscall **450** · kernel `sys_set_mempolicy_home_node` · source [`srcs/450.inc`](../../../srcs/450.inc)

```text
set_mempolicy_home_node start, len, home_node, flags
```

Sets the home NUMA node of a memory policy.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `start` | `rdi` | value | `unsigned long` |
| `len` | `rsi` | value | `unsigned long` |
| `home_node` | `rdx` | value | `unsigned long` |
| `flags` | `r10` | value | `unsigned long` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    set_mempolicy_home_node 1, 64, 4096, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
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
    mov r13, 0
    set_mempolicy_home_node rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    set_mempolicy_home_node 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
