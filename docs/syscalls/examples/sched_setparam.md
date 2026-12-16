# sched_setparam

Syscall **142** · kernel `sys_sched_setparam` · source [`srcs/142.inc`](../../../srcs/142.inc)

```text
sched_setparam pid, param
```

Sets the scheduling parameters of a process.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `pid` | `rdi` | value | `pid_t` |
| `param` | `rsi` | pointer | `struct sched_param *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    sched_setparam 0, p_param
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
    mov rbp, p_param
    sched_setparam rbx, rbp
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
    sched_setparam 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_param rb 256
```
