# rt_sigaction

Syscall **13** · kernel `sys_rt_sigaction` · source [`srcs/13.inc`](../../../srcs/13.inc)

```text
rt_sigaction sig, act, oact, sigsetsize
```

Installs a signal handler.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `sig` | `rdi` | value | signal number |
| `act` | `rsi` | pointer | new `struct sigaction` |
| `oact` | `rdx` | pointer | old `struct sigaction`, `0` = none |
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
    rt_sigaction 15, p_act, p_oact, 2
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_act rb 256
p_oact rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 15
    mov rbp, p_act
    mov r12, p_oact
    mov r13, 2
    rt_sigaction rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_act rb 256
p_oact rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    rt_sigaction 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_act rb 256
p_oact rb 256
```
