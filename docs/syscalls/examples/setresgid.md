# setresgid

Syscall **119** · kernel `sys_setresgid` · source [`srcs/119.inc`](../../../srcs/119.inc)

```text
setresgid rgid, egid, sgid
```

Sets the real, effective and saved group ids.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `rgid` | `rdi` | value | `gid_t` |
| `egid` | `rsi` | value | `gid_t` |
| `sgid` | `rdx` | value | `gid_t` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    setresgid 1, 64, 4096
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
    setresgid rbx, rbp, r12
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
    setresgid 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
