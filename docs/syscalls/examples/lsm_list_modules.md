# lsm_list_modules

Syscall **461** · kernel `sys_lsm_list_modules` · source [`srcs/461.inc`](../../../srcs/461.inc)

```text
lsm_list_modules ids, size, flags
```

Lists active Linux Security Modules.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `ids` | `rdi` | pointer | `u64 *` |
| `size` | `rsi` | pointer | `u32 *` |
| `flags` | `rdx` | value | `u32` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    lsm_list_modules p_ids, p_size, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_ids rb 256
p_size rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_ids
    mov rbp, p_size
    mov r12, 0
    lsm_list_modules rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_ids rb 256
p_size rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    lsm_list_modules 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_ids rb 256
p_size rb 256
```
