# utimes

Syscall **235** · kernel `sys_utimes` · source [`srcs/235.inc`](../../../srcs/235.inc)

```text
utimes filename, utimes_arg
```

Changes the access and modification times of a file.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `filename` | `rdi` | pointer | `char *` |
| `utimes_arg` | `rsi` | pointer | `struct __kernel_old_timeval *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    utimes p_filename, p_utimes_arg
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_filename db '/tmp/flib_example', 0
p_utimes_arg rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_filename
    mov rbp, p_utimes_arg
    utimes rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_filename db '/tmp/flib_example', 0
p_utimes_arg rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    utimes 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_filename db '/tmp/flib_example', 0
p_utimes_arg rb 256
```
