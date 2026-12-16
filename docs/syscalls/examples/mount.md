# mount

Syscall **165** · kernel `sys_mount` · source [`srcs/165.inc`](../../../srcs/165.inc)

```text
mount dev_name, dir_name, type, flags, data
```

Mounts a filesystem.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `dev_name` | `rdi` | pointer | source |
| `dir_name` | `rsi` | pointer | target |
| `type` | `rdx` | pointer | filesystem type |
| `flags` | `r10` | value | `MS_*` flags |
| `data` | `r8` | pointer | filesystem options, `0` = none |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mount p_dev_name, p_dir_name, p_type, 0, p_data
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_dev_name db '/tmp/flib_example', 0
p_dir_name db '/tmp/flib_example', 0
p_type db '/tmp/flib_example', 0
p_data rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_dev_name
    mov rbp, p_dir_name
    mov r12, p_type
    mov r13, 0
    mov r14, p_data
    mount rbx, rbp, r12, r13, r14
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_dev_name db '/tmp/flib_example', 0
p_dir_name db '/tmp/flib_example', 0
p_type db '/tmp/flib_example', 0
p_data rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mount 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_dev_name db '/tmp/flib_example', 0
p_dir_name db '/tmp/flib_example', 0
p_type db '/tmp/flib_example', 0
p_data rb 256
```
