# map_shadow_stack

Syscall **453** · kernel `sys_map_shadow_stack` · source [`srcs/453.inc`](../../../srcs/453.inc)

```text
map_shadow_stack addr, size, flags
```

Maps a shadow stack.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `addr` | `rdi` | value | `unsigned long` |
| `size` | `rsi` | value | `unsigned long` |
| `flags` | `rdx` | value | `unsigned int` |

**Returns:** `rax` = address, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    map_shadow_stack 1, 64, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, 64
    mov r12, 0
    map_shadow_stack rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    map_shadow_stack 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
