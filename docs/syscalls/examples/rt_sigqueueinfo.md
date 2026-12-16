# rt_sigqueueinfo

Syscall **129** · kernel `sys_rt_sigqueueinfo` · source [`srcs/129.inc`](../../../srcs/129.inc)

```text
rt_sigqueueinfo pid, sig, uinfo
```

Queues a signal with data to a process.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `pid` | `rdi` | value | `pid_t` |
| `sig` | `rsi` | value | `int` |
| `uinfo` | `rdx` | pointer | `siginfo_t *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    rt_sigqueueinfo 0, 15, p_uinfo
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_uinfo rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 0
    mov rbp, 15
    mov r12, p_uinfo
    rt_sigqueueinfo rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_uinfo rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    rt_sigqueueinfo 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_uinfo rb 256
```
