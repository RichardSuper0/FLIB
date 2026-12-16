# lsm_get_self_attr

Syscall **459** · kernel `sys_lsm_get_self_attr` · source [`srcs/459.inc`](../../../srcs/459.inc)

```text
lsm_get_self_attr attr, ctx, size, flags
```

Gets a Linux Security Module attribute of the caller.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `attr` | `rdi` | value | `unsigned int` |
| `ctx` | `rsi` | pointer | `struct lsm_ctx *` |
| `size` | `rdx` | pointer | `u32 *` |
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
    lsm_get_self_attr 1, p_ctx, p_size, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_ctx rb 256
p_size rb 256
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
    mov r12, p_size
    mov r13, 0
    lsm_get_self_attr rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_ctx rb 256
p_size rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    lsm_get_self_attr 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_ctx rb 256
p_size rb 256
```
