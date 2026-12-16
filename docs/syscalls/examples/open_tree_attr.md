# open_tree_attr

Syscall **467** · kernel `sys_open_tree_attr` · source [`srcs/467.inc`](../../../srcs/467.inc)

```text
open_tree_attr dfd, path, flags, uattr, usize
```

Opens a mount tree and changes its attributes.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `dfd` | `rdi` | value | `int` |
| `path` | `rsi` | pointer | `const char *` |
| `flags` | `rdx` | value | `unsigned` |
| `uattr` | `r10` | pointer | `struct mount_attr *` |
| `usize` | `r8` | value | `size_t` |

**Returns:** `rax` = new file descriptor, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    open_tree_attr -100, p_path, 0, p_uattr, -1
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_path db '/tmp/flib_example', 0
p_uattr rb 256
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
    mov r12, 0
    mov r13, p_uattr
    mov r14, -1
    open_tree_attr rbx, rbp, r12, r13, r14
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_path db '/tmp/flib_example', 0
p_uattr rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    open_tree_attr 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_path db '/tmp/flib_example', 0
p_uattr rb 256
```
