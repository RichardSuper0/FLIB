# lstat

Syscall **6** · kernel `sys_lstat` · source [`srcs/6.inc`](../../../srcs/6.inc)

```text
lstat file, buf
```

Gets file status without following a final symlink.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `file` | `rdi` | pointer | path |
| `buf` | `rsi` | pointer | `struct stat` buffer (144 bytes) |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    lstat p_file, p_buf
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_file db '/tmp/flib_example', 0
p_buf rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_file
    mov rbp, p_buf
    lstat rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_file db '/tmp/flib_example', 0
p_buf rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    lstat 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_file db '/tmp/flib_example', 0
p_buf rb 256
```
