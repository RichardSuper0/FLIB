# utime

Syscall **132** · kernel `sys_utime` · source [`srcs/132.inc`](../../../srcs/132.inc)

```text
utime filename, tms
```

Changes the access and modification times of a file (legacy).

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `filename` | `rdi` | pointer | `char *` |
| `tms` | `rsi` | pointer | `struct utimbuf *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    utime p_filename, p_tms
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_filename db '/tmp/flib_example', 0
p_tms rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_filename
    mov rbp, p_tms
    utime rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_filename db '/tmp/flib_example', 0
p_tms rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    utime 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_filename db '/tmp/flib_example', 0
p_tms rb 256
```
