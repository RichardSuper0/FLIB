# mlock2

Syscall **325** · kernel `sys_mlock2` · source [`srcs/325.inc`](../../../srcs/325.inc)

```text
mlock2 start, len, flags
```

Locks pages in memory, with flags.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `start` | `rdi` | value | `unsigned long` |
| `len` | `rsi` | value | `size_t` |
| `flags` | `rdx` | value | `int` |

**Returns:** `rax` = result, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mlock2 1, 64, 0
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
    mlock2 rbx, rbp, r12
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
    mlock2 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
