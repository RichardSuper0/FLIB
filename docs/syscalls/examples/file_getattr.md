# file_getattr

Syscall **468** · kernel `sys_file_getattr` · source [`srcs/468.inc`](../../../srcs/468.inc)

```text
file_getattr dfd, filename, attr, usize, at_flags
```

Gets the filesystem attributes of a file.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `dfd` | `rdi` | value | `int` |
| `filename` | `rsi` | pointer | `const char *` |
| `attr` | `rdx` | pointer | `struct file_attr *` |
| `usize` | `r10` | value | `size_t` |
| `at_flags` | `r8` | value | `unsigned int` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    file_getattr -100, p_filename, p_attr, 2, -1
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_filename db '/tmp/flib_example', 0
p_attr rb 256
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
    mov r12, p_attr
    mov r13, 2
    mov r14, -1
    file_getattr rbx, rbp, r12, r13, r14
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_filename db '/tmp/flib_example', 0
p_attr rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    file_getattr 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_filename db '/tmp/flib_example', 0
p_attr rb 256
```
