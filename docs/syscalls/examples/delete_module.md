# delete_module

Syscall **176** · kernel `sys_delete_module` · source [`srcs/176.inc`](../../../srcs/176.inc)

```text
delete_module name_user, flags
```

Unloads a kernel module.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `name_user` | `rdi` | pointer | `const char *` |
| `flags` | `rsi` | value | `unsigned int` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    delete_module p_name_user, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_name_user db '/tmp/flib_example', 0
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_name_user
    mov rbp, 0
    delete_module rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_name_user db '/tmp/flib_example', 0
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    delete_module 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_name_user db '/tmp/flib_example', 0
```
