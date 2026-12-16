# fspick

Syscall **433** · kernel `sys_fspick` · source [`srcs/433.inc`](../../../srcs/433.inc)

```text
fspick dfd, path, flags
```

Opens a filesystem context for an existing mount.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `dfd` | `rdi` | value | `int` |
| `path` | `rsi` | pointer | `const char *` |
| `flags` | `rdx` | value | `unsigned int` |

**Returns:** `rax` = new file descriptor, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    fspick -100, p_path, 0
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
    mov rbx, -100
    mov rbp, p_path
    mov r12, 0
    fspick rbx, rbp, r12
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
    fspick 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_path db '/tmp/flib_example', 0
```
