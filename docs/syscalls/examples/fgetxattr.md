# fgetxattr

Syscall **193** · kernel `sys_fgetxattr` · source [`srcs/193.inc`](../../../srcs/193.inc)

```text
fgetxattr fd, name, value, size
```

Gets an extended attribute by descriptor.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | `int` |
| `name` | `rsi` | pointer | `const char *` |
| `value` | `rdx` | pointer | `void *` |
| `size` | `r10` | value | `size_t` |

**Returns:** `rax` = number of items or bytes, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    fgetxattr 3, p_name, p_value, 64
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
    fgetxattr rbx, rbp, r12, r13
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
    fgetxattr 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_name db '/tmp/flib_example', 0
p_value rb 256
```
