# mknod

Syscall **133** · kernel `sys_mknod` · source [`srcs/133.inc`](../../../srcs/133.inc)

```text
mknod filename, mode, dev
```

Creates a filesystem node.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `filename` | `rdi` | pointer | `const char *` |
| `mode` | `rsi` | value | `umode_t` |
| `dev` | `rdx` | value | `unsigned` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mknod p_filename, 644o, 4096
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_filename db '/tmp/flib_example', 0
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_filename
    mov rbp, 644o
    mov r12, 4096
    mknod rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_filename db '/tmp/flib_example', 0
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mknod 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_filename db '/tmp/flib_example', 0
```
