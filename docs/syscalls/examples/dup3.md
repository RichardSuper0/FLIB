# dup3

Syscall **292** · kernel `sys_dup3` · source [`srcs/292.inc`](../../../srcs/292.inc)

```text
dup3 oldfd, newfd, flags
```

Duplicates a descriptor with flags.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `oldfd` | `rdi` | value | source descriptor |
| `newfd` | `rsi` | value | target descriptor |
| `flags` | `rdx` | value | `80000h` = `O_CLOEXEC` |

**Returns:** `rax` = `newfd`, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    dup3 3, 4, 0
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
    mov r12, 0
    dup3 rbx, rbp, r12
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
    dup3 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
