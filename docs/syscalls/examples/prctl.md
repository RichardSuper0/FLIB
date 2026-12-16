# prctl

Syscall **157** · kernel `sys_prctl` · source [`srcs/157.inc`](../../../srcs/157.inc)

```text
prctl option, arg2, arg3, arg4, arg5
```

Process control.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `option` | `rdi` | value | `PR_*` option |
| `arg2` | `rsi` | value | argument 2 |
| `arg3` | `rdx` | value | argument 3 |
| `arg4` | `r10` | value | argument 4 |
| `arg5` | `r8` | value | argument 5 |

**Returns:** `rax` = result, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    prctl 1, 64, 4096, 2, -1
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
    mov r12, 4096
    mov r13, 2
    mov r14, -1
    prctl rbx, rbp, r12, r13, r14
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
    prctl 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
