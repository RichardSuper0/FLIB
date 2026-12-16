# lgetxattr

Syscall **192** · kernel `sys_lgetxattr` · source [`srcs/192.inc`](../../../srcs/192.inc)

```text
lgetxattr path, name, value, size
```

Gets an extended attribute without following a final symlink.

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
    lgetxattr p_path, p_name, p_value, 64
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
    lgetxattr rbx, rbp, r12, r13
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
    lgetxattr 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_path db '/tmp/flib_example', 0
p_name db '/tmp/flib_example', 0
p_value rb 256
```
