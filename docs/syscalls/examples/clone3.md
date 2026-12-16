# clone3

Syscall **435** · kernel `sys_clone3` · source [`srcs/435.inc`](../../../srcs/435.inc)

```text
clone3 uargs, size
```

Creates a child with extended arguments.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `uargs` | `rdi` | pointer | `struct clone_args` |
| `size` | `rsi` | value | size of the structure |

**Returns:** `rax` = child tid in the parent, `0` in the child, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    clone3 p_uargs, 64
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_uargs rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_uargs
    mov rbp, 64
    clone3 rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_uargs rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    clone3 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_uargs rb 256
```
