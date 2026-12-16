# rt_sigsuspend

Syscall **130** · kernel `sys_rt_sigsuspend` · source [`srcs/130.inc`](../../../srcs/130.inc)

```text
rt_sigsuspend unewset, sigsetsize
```

Replaces the signal mask and waits for a signal.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `unewset` | `rdi` | pointer | `sigset_t *` |
| `sigsetsize` | `rsi` | value | `size_t` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    rt_sigsuspend p_unewset, 64
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_unewset rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_unewset
    mov rbp, 64
    rt_sigsuspend rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_unewset rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    rt_sigsuspend 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_unewset rb 256
```
