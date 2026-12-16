# seccomp

Syscall **317** · kernel `sys_seccomp` · source [`srcs/317.inc`](../../../srcs/317.inc)

```text
seccomp op, flags, uargs
```

Operates on the secure computing state.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `op` | `rdi` | value | `unsigned int` |
| `flags` | `rsi` | value | `unsigned int` |
| `uargs` | `rdx` | pointer | `void *` |

**Returns:** `rax` = result, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    seccomp 1, 0, p_uargs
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
    mov rbx, 1
    mov rbp, 0
    mov r12, p_uargs
    seccomp rbx, rbp, r12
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
    seccomp 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_uargs rb 256
```
