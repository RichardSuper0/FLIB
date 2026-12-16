# lsm_set_self_attr

Syscall **460** · kernel `sys_lsm_set_self_attr` · source [`srcs/460.inc`](../../../srcs/460.inc)

```text
lsm_set_self_attr attr, ctx, size, flags
```

Sets a Linux Security Module attribute of the caller.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `attr` | `rdi` | value | `unsigned int` |
| `ctx` | `rsi` | pointer | `struct lsm_ctx *` |
| `size` | `rdx` | value | `u32` |
| `flags` | `r10` | value | `u32` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    lsm_set_self_attr 1, p_ctx, 64, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_ctx rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, p_ctx
    mov r12, 64
    mov r13, 0
    lsm_set_self_attr rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_ctx rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    lsm_set_self_attr 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_ctx rb 256
```
