# listxattrat

Syscall **465** · kernel `sys_listxattrat` · source [`srcs/465.inc`](../../../srcs/465.inc)

```text
listxattrat dfd, path, at_flags, lst, size
```

Lists extended attributes relative to a directory.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `dfd` | `rdi` | value | `int` |
| `path` | `rsi` | pointer | `const char *` |
| `at_flags` | `rdx` | value | `unsigned int` |
| `lst` | `r10` | pointer | `char *` |
| `size` | `r8` | value | `size_t` |

**Returns:** `rax` = number of items or bytes, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    listxattrat -100, p_path, 4096, p_lst, 64
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_path db '/tmp/flib_example', 0
p_lst rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, -100
    mov rbp, p_path
    mov r12, 4096
    mov r13, p_lst
    mov r14, 64
    listxattrat rbx, rbp, r12, r13, r14
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_path db '/tmp/flib_example', 0
p_lst rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    listxattrat 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_path db '/tmp/flib_example', 0
p_lst rb 256
```
