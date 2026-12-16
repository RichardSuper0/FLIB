# signalfd

Syscall **282** · kernel `sys_signalfd` · source [`srcs/282.inc`](../../../srcs/282.inc)

```text
signalfd ufd, user_mask, sizemask
```

Creates a descriptor for signals.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `ufd` | `rdi` | value | `int` |
| `user_mask` | `rsi` | pointer | `sigset_t *` |
| `sizemask` | `rdx` | value | `size_t` |

**Returns:** `rax` = new file descriptor, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    signalfd 1, p_user_mask, 4096
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_user_mask rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, p_user_mask
    mov r12, 4096
    signalfd rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_user_mask rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    signalfd 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_user_mask rb 256
```
