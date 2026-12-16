# statmount

Syscall **457** · kernel `sys_statmount` · source [`srcs/457.inc`](../../../srcs/457.inc)

```text
statmount req, buf, bufsize, flags
```

Gets information about a mount.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `req` | `rdi` | pointer | `const struct mnt_id_req *` |
| `buf` | `rsi` | pointer | `struct statmount *` |
| `bufsize` | `rdx` | value | `size_t` |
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
    statmount p_req, p_buf, 4096, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_req rb 256
p_buf rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_req
    mov rbp, p_buf
    mov r12, 4096
    mov r13, 0
    statmount rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_req rb 256
p_buf rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    statmount 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_req rb 256
p_buf rb 256
```
