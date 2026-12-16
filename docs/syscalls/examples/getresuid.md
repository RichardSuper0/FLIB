# getresuid

Syscall **118** · kernel `sys_getresuid` · source [`srcs/118.inc`](../../../srcs/118.inc)

```text
getresuid ruid, euid, suid
```

Gets the real, effective and saved user ids.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `ruid` | `rdi` | pointer | `uid_t *` |
| `euid` | `rsi` | pointer | `uid_t *` |
| `suid` | `rdx` | pointer | `uid_t *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    getresuid p_ruid, p_euid, p_suid
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_ruid rb 256
p_euid rb 256
p_suid rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_ruid
    mov rbp, p_euid
    mov r12, p_suid
    getresuid rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_ruid rb 256
p_euid rb 256
p_suid rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    getresuid 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_ruid rb 256
p_euid rb 256
p_suid rb 256
```
