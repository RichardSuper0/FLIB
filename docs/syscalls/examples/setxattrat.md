# setxattrat

Syscall **463** · kernel `sys_setxattrat` · source [`srcs/463.inc`](../../../srcs/463.inc)

```text
setxattrat dfd, path, at_flags, name, args, size
```

Sets an extended attribute relative to a directory.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `dfd` | `rdi` | value | `int` |
| `path` | `rsi` | pointer | `const char *` |
| `at_flags` | `rdx` | value | `unsigned int` |
| `name` | `r10` | pointer | `const char *` |
| `args` | `r8` | pointer | `const struct xattr_args *` |
| `size` | `r9` | value | `size_t` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    setxattrat -100, p_path, 4096, p_name, p_args, 64
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_path db '/tmp/flib_example', 0
p_name db '/tmp/flib_example', 0
p_args rb 256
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
    mov r13, p_name
    mov r14, p_args
    mov r15, 64
    setxattrat rbx, rbp, r12, r13, r14, r15
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_path db '/tmp/flib_example', 0
p_name db '/tmp/flib_example', 0
p_args rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    setxattrat 0, 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_path db '/tmp/flib_example', 0
p_name db '/tmp/flib_example', 0
p_args rb 256
```
