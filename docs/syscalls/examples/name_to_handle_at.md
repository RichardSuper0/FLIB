# name_to_handle_at

Syscall **303** · kernel `sys_name_to_handle_at` · source [`srcs/303.inc`](../../../srcs/303.inc)

```text
name_to_handle_at dfd, name, handle, mnt_id, flag
```

Gets a file handle for a path.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `dfd` | `rdi` | value | `int` |
| `name` | `rsi` | pointer | `const char *` |
| `handle` | `rdx` | pointer | `struct file_handle *` |
| `mnt_id` | `r10` | pointer | `void *` |
| `flag` | `r8` | value | `int` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    name_to_handle_at -100, p_name, p_handle, p_mnt_id, -1
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_name db '/tmp/flib_example', 0
p_handle rb 256
p_mnt_id rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, -100
    mov rbp, p_name
    mov r12, p_handle
    mov r13, p_mnt_id
    mov r14, -1
    name_to_handle_at rbx, rbp, r12, r13, r14
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_name db '/tmp/flib_example', 0
p_handle rb 256
p_mnt_id rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    name_to_handle_at 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_name db '/tmp/flib_example', 0
p_handle rb 256
p_mnt_id rb 256
```
