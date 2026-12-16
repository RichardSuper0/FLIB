# keyctl

Syscall **250** · kernel `sys_keyctl` · source [`srcs/250.inc`](../../../srcs/250.inc)

```text
keyctl cmd, arg2, arg3, arg4, arg5
```

Manipulates the kernel keyring.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `cmd` | `rdi` | value | `int` |
| `arg2` | `rsi` | value | `unsigned long` |
| `arg3` | `rdx` | value | `unsigned long` |
| `arg4` | `r10` | value | `unsigned long` |
| `arg5` | `r8` | value | `unsigned long` |

**Returns:** `rax` = result, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    keyctl 0, 64, 4096, 2, -1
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
    mov rbx, 0
    mov rbp, 64
    mov r12, 4096
    mov r13, 2
    mov r14, -1
    keyctl rbx, rbp, r12, r13, r14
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
    keyctl 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
