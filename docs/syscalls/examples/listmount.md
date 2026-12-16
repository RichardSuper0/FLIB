# listmount

Syscall **458** · kernel `sys_listmount` · source [`srcs/458.inc`](../../../srcs/458.inc)

```text
listmount req, mnt_ids, nr_mnt_ids, flags
```

Lists mounts.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `req` | `rdi` | pointer | `const struct mnt_id_req *` |
| `mnt_ids` | `rsi` | pointer | `u64 *` |
| `nr_mnt_ids` | `rdx` | value | `size_t` |
| `flags` | `r10` | value | `unsigned int` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    listmount p_req, p_mnt_ids, 4096, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_req rb 256
p_mnt_ids rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_req
    mov rbp, p_mnt_ids
    mov r12, 4096
    mov r13, 0
    listmount rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_req rb 256
p_mnt_ids rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    listmount 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_req rb 256
p_mnt_ids rb 256
```
