# dup2

Syscall **33** · kernel `sys_dup2` · source [`srcs/33.inc`](../../../srcs/33.inc)

```text
dup2 oldfd, newfd
```

Duplicates a descriptor onto a given number.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `oldfd` | `rdi` | value | source descriptor |
| `newfd` | `rsi` | value | target descriptor |

**Returns:** `rax` = `newfd`, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    dup2 3, 4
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
    mov rbx, 3
    mov rbp, 4
    dup2 rbx, rbp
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
    dup2 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
