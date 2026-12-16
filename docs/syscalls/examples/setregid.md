# setregid

Syscall **114** · kernel `sys_setregid` · source [`srcs/114.inc`](../../../srcs/114.inc)

```text
setregid rgid, egid
```

Sets real and effective group ids.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `rgid` | `rdi` | value | real gid, `-1` = keep |
| `egid` | `rsi` | value | effective gid, `-1` = keep |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    setregid 1, 64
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
    setregid rbx, rbp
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
    setregid 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
