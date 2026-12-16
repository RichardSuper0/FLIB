# signalfd4

Syscall **289** · kernel `sys_signalfd4` · source [`srcs/289.inc`](../../../srcs/289.inc)

```text
signalfd4 ufd, user_mask, sizemask, flags
```

Creates a descriptor for signals, with flags.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `ufd` | `rdi` | value | `int` |
| `user_mask` | `rsi` | pointer | `sigset_t *` |
| `sizemask` | `rdx` | value | `size_t` |
| `flags` | `r10` | value | `int` |

**Returns:** `rax` = new file descriptor, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    signalfd4 1, p_user_mask, 4096, 0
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
    mov r13, 0
    signalfd4 rbx, rbp, r12, r13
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
    signalfd4 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_user_mask rb 256
```
