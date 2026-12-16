# rt_tgsigqueueinfo

Syscall **297** · kernel `sys_rt_tgsigqueueinfo` · source [`srcs/297.inc`](../../../srcs/297.inc)

```text
rt_tgsigqueueinfo tgid, pid, sig, uinfo
```

Queues a signal with data to a thread of a group.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `tgid` | `rdi` | value | `pid_t` |
| `pid` | `rsi` | value | `pid_t` |
| `sig` | `rdx` | value | `int` |
| `uinfo` | `r10` | pointer | `siginfo_t *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    rt_tgsigqueueinfo 1, 0, 15, p_uinfo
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
    mov rbx, 1
    mov rbp, 0
    mov r12, 15
    mov r13, p_uinfo
    rt_tgsigqueueinfo rbx, rbp, r12, r13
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
    rt_tgsigqueueinfo 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_uinfo rb 256
```
