# chown

Syscall **92** · kernel `sys_chown` · source [`srcs/92.inc`](../../../srcs/92.inc)

```text
chown file, user, group
```

Changes ownership by path.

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
    chown p_file, 64, 4096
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
    chown rbx, rbp, r12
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
    chown 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_file db '/tmp/flib_example', 0
```
