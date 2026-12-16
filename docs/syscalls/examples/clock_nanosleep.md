# clock_nanosleep

Syscall **230** · kernel `sys_clock_nanosleep` · source [`srcs/230.inc`](../../../srcs/230.inc)

```text
clock_nanosleep clk, flags, rqtp, rmtp
```

Sleeps on a given clock.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `clk` | `rdi` | value | clock id |
| `flags` | `rsi` | value | `1` = absolute time |
| `rqtp` | `rdx` | pointer | requested time |
| `rmtp` | `r10` | pointer | remaining time, `0` = none |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    clock_nanosleep 1, 0, p_rqtp, p_rmtp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_rqtp rb 256
p_rmtp rb 256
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
    mov r12, p_rqtp
    mov r13, p_rmtp
    clock_nanosleep rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_rqtp rb 256
p_rmtp rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    clock_nanosleep 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_rqtp rb 256
p_rmtp rb 256
```
