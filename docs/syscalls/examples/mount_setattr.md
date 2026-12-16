# mount_setattr

Syscall **442** · kernel `sys_mount_setattr` · source [`srcs/442.inc`](../../../srcs/442.inc)

```text
mount_setattr dfd, path, flags, uattr, usize
```

Changes the properties of a mount.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `dfd` | `rdi` | value | `int` |
| `path` | `rsi` | pointer | `const char *` |
| `flags` | `rdx` | value | `unsigned int` |
| `uattr` | `r10` | pointer | `struct mount_attr *` |
| `usize` | `r8` | value | `size_t` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mount_setattr -100, p_path, 0, p_uattr, -1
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
    mount_setattr rbx, rbp, r12, r13, r14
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
    mount_setattr 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_path db '/tmp/flib_example', 0
p_uattr rb 256
```
