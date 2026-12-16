# futimesat

Syscall **261** · kernel `sys_futimesat` · source [`srcs/261.inc`](../../../srcs/261.inc)

```text
futimesat dfd, filename, utimes_arg
```

Changes file times relative to a directory (obsolete).

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `dfd` | `rdi` | value | `int` |
| `filename` | `rsi` | pointer | `const char *` |
| `utimes_arg` | `rdx` | pointer | `struct __kernel_old_timeval *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    futimesat -100, p_filename, p_utimes_arg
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
    mov rbx, -100
    mov rbp, p_filename
    mov r12, p_utimes_arg
    futimesat rbx, rbp, r12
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
    futimesat 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_filename db '/tmp/flib_example', 0
p_utimes_arg rb 256
```
