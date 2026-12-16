# ioprio_get

Syscall **252** · kernel `sys_ioprio_get` · source [`srcs/252.inc`](../../../srcs/252.inc)

```text
ioprio_get which, who
```

Gets the I/O scheduling class and priority.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `which` | `rdi` | value | `int` |
| `who` | `rsi` | value | `int` |

**Returns:** `rax` = I/O priority, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    ioprio_get 1, 64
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
    ioprio_get rbx, rbp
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
    ioprio_get 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
