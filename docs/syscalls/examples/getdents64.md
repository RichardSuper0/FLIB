# getdents64

Syscall **217** · kernel `sys_getdents64` · source [`srcs/217.inc`](../../../srcs/217.inc)

```text
getdents64 fd, dirent, count
```

Reads directory entries.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | directory descriptor |
| `dirent` | `rsi` | pointer | buffer |
| `count` | `rdx` | value | buffer size |

**Returns:** `rax` = number of bytes, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    getdents64 3, p_dirent, 64
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_dirent rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 3
    mov rbp, p_dirent
    mov r12, 64
    getdents64 rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_dirent rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    getdents64 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_dirent rb 256
```
