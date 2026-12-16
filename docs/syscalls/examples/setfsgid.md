# setfsgid

Syscall **123** · kernel `sys_setfsgid` · source [`srcs/123.inc`](../../../srcs/123.inc)

```text
setfsgid gid
```

Sets the filesystem group id.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `gid` | `rdi` | value | `gid_t` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    setfsgid 1000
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
    mov rbx, 1000
    setfsgid rbx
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
    setfsgid 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
