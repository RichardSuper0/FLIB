# access

Syscall **21** · kernel `sys_access` · source [`srcs/21.inc`](../../../srcs/21.inc)

```text
access file, mode
```

Checks file permissions.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `file` | `rdi` | pointer | path |
| `mode` | `rsi` | value | `0` F_OK, `1` X_OK, `2` W_OK, `4` R_OK |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    access p_file, 644o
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
    mov rbp, 644o
    access rbx, rbp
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
    access 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_file db '/tmp/flib_example', 0
```
