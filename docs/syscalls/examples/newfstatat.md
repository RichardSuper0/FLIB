# newfstatat

Syscall **262** · kernel `sys_newfstatat` · source [`srcs/262.inc`](../../../srcs/262.inc)

```text
newfstatat dfd, file, buf, flag
```

Gets file status relative to a directory.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `dfd` | `rdi` | value | directory descriptor |
| `file` | `rsi` | pointer | path |
| `buf` | `rdx` | pointer | `struct stat` |
| `flag` | `r10` | value | `100h` = `AT_SYMLINK_NOFOLLOW` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    newfstatat -100, p_file, p_buf, 2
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
    mov rbx, -100
    mov rbp, p_file
    mov r12, p_buf
    mov r13, 2
    newfstatat rbx, rbp, r12, r13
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
    newfstatat 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_file db '/tmp/flib_example', 0
p_buf rb 256
```
