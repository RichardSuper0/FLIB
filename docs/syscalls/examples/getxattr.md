# getxattr

Syscall **191** · kernel `sys_getxattr` · source [`srcs/191.inc`](../../../srcs/191.inc)

```text
getxattr path, name, value, size
```

Gets an extended attribute by path.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `path` | `rdi` | pointer | `const char *` |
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
    getxattr p_path, p_name, p_value, 64
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_path db '/tmp/flib_example', 0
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
    mov rbx, p_path
    mov rbp, p_name
    mov r12, p_value
    mov r13, 64
    getxattr rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_path db '/tmp/flib_example', 0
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
    getxattr 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_path db '/tmp/flib_example', 0
p_name db '/tmp/flib_example', 0
p_value rb 256
```
