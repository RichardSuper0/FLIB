# sched_setscheduler

Syscall **144** · kernel `sys_sched_setscheduler` · source [`srcs/144.inc`](../../../srcs/144.inc)

```text
sched_setscheduler pid, policy, param
```

Sets the scheduling policy and parameters of a process.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `pid` | `rdi` | value | `pid_t` |
| `policy` | `rsi` | value | `int` |
| `param` | `rdx` | pointer | `struct sched_param *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    sched_setscheduler 0, 64, p_param
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_param rb 256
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
    mov r12, p_param
    sched_setscheduler rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_param rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    sched_setscheduler 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_param rb 256
```
