# rt_sigtimedwait

Syscall **128** · kernel `sys_rt_sigtimedwait` · source [`srcs/128.inc`](../../../srcs/128.inc)

```text
rt_sigtimedwait uthese, uinfo, uts, sigsetsize
```

Waits for a signal from a set, with a timeout.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `uthese` | `rdi` | pointer | `const sigset_t *` |
| `uinfo` | `rsi` | pointer | `siginfo_t *` |
| `uts` | `rdx` | pointer | `const struct __kernel_timespec *` |
| `sigsetsize` | `r10` | value | `size_t` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    rt_sigtimedwait p_uthese, p_uinfo, p_uts, 2
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_uthese rb 256
p_uinfo rb 256
p_uts rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_uthese
    mov rbp, p_uinfo
    mov r12, p_uts
    mov r13, 2
    rt_sigtimedwait rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_uthese rb 256
p_uinfo rb 256
p_uts rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    rt_sigtimedwait 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_uthese rb 256
p_uinfo rb 256
p_uts rb 256
```
