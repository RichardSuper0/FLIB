# lchown

Syscall **94** · kernel `sys_lchown` · source [`srcs/94.inc`](../../../srcs/94.inc)

```text
lchown file, user, group
```

Changes ownership without following a final symlink.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `file` | `rdi` | pointer | path |
| `user` | `rsi` | value | uid, `-1` = keep |
| `group` | `rdx` | value | gid, `-1` = keep |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    lchown p_file, 64, 4096
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_file db '/tmp/flib_example', 0
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_file
    mov rbp, 64
    mov r12, 4096
    lchown rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_file db '/tmp/flib_example', 0
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    lchown 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_file db '/tmp/flib_example', 0
```
