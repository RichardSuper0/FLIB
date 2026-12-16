# reboot

Syscall **169** · kernel `sys_reboot` · source [`srcs/169.inc`](../../../srcs/169.inc)

```text
reboot magic1, magic2, cmd, arg
```

Reboots or powers off the system.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `magic1` | `rdi` | value | `int` |
| `magic2` | `rsi` | value | `int` |
| `cmd` | `rdx` | value | `unsigned int` |
| `arg` | `r10` | pointer | `void *` |

**Returns:** does not return on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    reboot 1, 64, 0, p_arg
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_arg rb 256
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
    mov r13, p_arg
    reboot rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_arg rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    reboot 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_arg rb 256
```
