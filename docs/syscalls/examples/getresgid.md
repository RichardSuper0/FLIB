# getresgid

Syscall **120** · kernel `sys_getresgid` · source [`srcs/120.inc`](../../../srcs/120.inc)

```text
getresgid rgid, egid, sgid
```

Gets the real, effective and saved group ids.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `rgid` | `rdi` | pointer | `gid_t *` |
| `egid` | `rsi` | pointer | `gid_t *` |
| `sgid` | `rdx` | pointer | `gid_t *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    getresgid p_rgid, p_egid, p_sgid
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_rgid rb 256
p_egid rb 256
p_sgid rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_rgid
    mov rbp, p_egid
    mov r12, p_sgid
    getresgid rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_rgid rb 256
p_egid rb 256
p_sgid rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    getresgid 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_rgid rb 256
p_egid rb 256
p_sgid rb 256
```
