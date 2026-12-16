# inotify_add_watch

Syscall **254** · kernel `sys_inotify_add_watch` · source [`srcs/254.inc`](../../../srcs/254.inc)

```text
inotify_add_watch fd, path, mask
```

Adds a watch to an inotify instance.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | `int` |
| `path` | `rsi` | pointer | `const char *` |
| `mask` | `rdx` | value | `u32` |

**Returns:** `rax` = watch descriptor, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    inotify_add_watch 3, p_path, 4096
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_path db '/tmp/flib_example', 0
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 3
    mov rbp, p_path
    mov r12, 4096
    inotify_add_watch rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_path db '/tmp/flib_example', 0
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    inotify_add_watch 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_path db '/tmp/flib_example', 0
```
