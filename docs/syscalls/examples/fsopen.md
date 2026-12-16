# fsopen

Syscall **430** · kernel `sys_fsopen` · source [`srcs/430.inc`](../../../srcs/430.inc)

```text
fsopen fs_name, flags
```

Opens a filesystem context.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fs_name` | `rdi` | pointer | `const char *` |
| `flags` | `rsi` | value | `unsigned int` |

**Returns:** `rax` = new file descriptor, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    fsopen p_fs_name, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_fs_name db '/tmp/flib_example', 0
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_fs_name
    mov rbp, 0
    fsopen rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_fs_name db '/tmp/flib_example', 0
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    fsopen 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_fs_name db '/tmp/flib_example', 0
```
