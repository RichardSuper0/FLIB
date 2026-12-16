# futex

Syscall **202** · kernel `sys_futex` · source [`srcs/202.inc`](../../../srcs/202.inc)

```text
futex uaddr, op, val, utime_arg, uaddr2, val3
```

Fast user-space locking.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `uaddr` | `rdi` | pointer | futex word |
| `op` | `rsi` | value | `0` WAIT, `1` WAKE (OR `80h` PRIVATE) |
| `val` | `rdx` | value | value |
| `utime_arg` | `r10` | pointer | timeout, `0` = none |
| `uaddr2` | `r8` | pointer | second futex word |
| `val3` | `r9` | value | value 3 |

**Returns:** `rax` = result, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    futex p_uaddr, 64, 4096, p_utime_arg, p_uaddr2, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_uaddr rb 256
p_utime_arg rb 256
p_uaddr2 rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_uaddr
    mov rbp, 64
    mov r12, 4096
    mov r13, p_utime_arg
    mov r14, p_uaddr2
    mov r15, 0
    futex rbx, rbp, r12, r13, r14, r15
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_uaddr rb 256
p_utime_arg rb 256
p_uaddr2 rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    futex 0, 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_uaddr rb 256
p_utime_arg rb 256
p_uaddr2 rb 256
```
