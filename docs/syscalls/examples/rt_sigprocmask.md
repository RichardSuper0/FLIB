# rt_sigprocmask

Syscall **14** · kernel `sys_rt_sigprocmask` · source [`srcs/14.inc`](../../../srcs/14.inc)

```text
rt_sigprocmask how, set, oset, sigsetsize
```

Examines or changes the blocked signals.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `how` | `rdi` | value | `0` BLOCK, `1` UNBLOCK, `2` SETMASK |
| `set` | `rsi` | pointer | new mask |
| `oset` | `rdx` | pointer | old mask, `0` = none |
| `sigsetsize` | `r10` | value | always `8` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    rt_sigprocmask 0, p_set, p_oset, 2
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_set rb 256
p_oset rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 0
    mov rbp, p_set
    mov r12, p_oset
    mov r13, 2
    rt_sigprocmask rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_set rb 256
p_oset rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    rt_sigprocmask 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_set rb 256
p_oset rb 256
```
