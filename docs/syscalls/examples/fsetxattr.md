# fsetxattr

Syscall **190** · kernel `sys_fsetxattr` · source [`srcs/190.inc`](../../../srcs/190.inc)

```text
fsetxattr fd, name, value, size, flags
```

Sets an extended attribute by descriptor.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | `int` |
| `name` | `rsi` | pointer | `const char *` |
| `value` | `rdx` | pointer | `const void *` |
| `size` | `r10` | value | `size_t` |
| `flags` | `r8` | value | `int` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    fsetxattr 3, p_name, p_value, 64, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_name db '/tmp/flib_example', 0
p_value rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 3
    mov rbp, p_name
    mov r12, p_value
    mov r13, 64
    mov r14, 0
    fsetxattr rbx, rbp, r12, r13, r14
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_name db '/tmp/flib_example', 0
p_value rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    fsetxattr 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_name db '/tmp/flib_example', 0
p_value rb 256
```
