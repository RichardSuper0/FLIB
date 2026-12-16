# semtimedop

Syscall **220** · kernel `sys_semtimedop` · source [`srcs/220.inc`](../../../srcs/220.inc)

```text
semtimedop semid, sops, nsops, timeout
```

Performs semaphore operations with a timeout.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `semid` | `rdi` | value | `int` |
| `sops` | `rsi` | pointer | `struct sembuf *` |
| `nsops` | `rdx` | value | `unsigned` |
| `timeout` | `r10` | pointer | `const struct __kernel_timespec *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    semtimedop 1, p_sops, 4096, p_timeout
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_sops rb 256
p_timeout rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, p_sops
    mov r12, 4096
    mov r13, p_timeout
    semtimedop rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_sops rb 256
p_timeout rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    semtimedop 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_sops rb 256
p_timeout rb 256
```
