# set_mempolicy

Syscall **238** · kernel `sys_set_mempolicy` · source [`srcs/238.inc`](../../../srcs/238.inc)

```text
set_mempolicy mode, nmask, maxnode
```

Sets the default NUMA memory policy.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `mode` | `rdi` | value | `int` |
| `nmask` | `rsi` | pointer | `const unsigned long *` |
| `maxnode` | `rdx` | value | `unsigned long` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    set_mempolicy 644o, p_nmask, 4096
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_nmask rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 644o
    mov rbp, p_nmask
    mov r12, 4096
    set_mempolicy rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_nmask rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    set_mempolicy 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_nmask rb 256
```
