# pidfd_send_signal

Syscall **424** · kernel `sys_pidfd_send_signal` · source [`srcs/424.inc`](../../../srcs/424.inc)

```text
pidfd_send_signal pidfd, sig, info, flags
```

Sends a signal through a pidfd.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `pidfd` | `rdi` | value | `int` |
| `sig` | `rsi` | value | `int` |
| `info` | `rdx` | pointer | `siginfo_t *` |
| `flags` | `r10` | value | `unsigned int` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    pidfd_send_signal 1, 15, p_info, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_info rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, 15
    mov r12, p_info
    mov r13, 0
    pidfd_send_signal rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_info rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    pidfd_send_signal 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_info rb 256
```
