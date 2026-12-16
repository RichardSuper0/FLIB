# move_mount

Syscall **429** · kernel `sys_move_mount` · source [`srcs/429.inc`](../../../srcs/429.inc)

```text
move_mount from_dfd, from_path, to_dfd, to_path, ms_flags
```

Moves a mount.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `from_dfd` | `rdi` | value | `int` |
| `from_path` | `rsi` | pointer | `const char *` |
| `to_dfd` | `rdx` | value | `int` |
| `to_path` | `r10` | pointer | `const char *` |
| `ms_flags` | `r8` | value | `unsigned int` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    move_mount 1, p_from_path, 4096, p_to_path, -1
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_from_path db '/tmp/flib_example', 0
p_to_path db '/tmp/flib_example', 0
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, p_from_path
    mov r12, 4096
    mov r13, p_to_path
    mov r14, -1
    move_mount rbx, rbp, r12, r13, r14
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_from_path db '/tmp/flib_example', 0
p_to_path db '/tmp/flib_example', 0
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    move_mount 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_from_path db '/tmp/flib_example', 0
p_to_path db '/tmp/flib_example', 0
```
