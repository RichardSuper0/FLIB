# setresuid

Syscall **117** · kernel `sys_setresuid` · source [`srcs/117.inc`](../../../srcs/117.inc)

```text
setresuid ruid, euid, suid
```

Sets the real, effective and saved user ids.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `ruid` | `rdi` | value | `uid_t` |
| `euid` | `rsi` | value | `uid_t` |
| `suid` | `rdx` | value | `uid_t` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    setresuid 1, 64, 4096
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
    setresuid rbx, rbp, r12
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
    setresuid 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
