# rt_sigpending

Syscall **127** · kernel `sys_rt_sigpending` · source [`srcs/127.inc`](../../../srcs/127.inc)

```text
rt_sigpending set, sigsetsize
```

Gets the set of pending signals.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `set` | `rdi` | pointer | `sigset_t *` |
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
    rt_sigpending p_set, 64
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_set rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_set
    mov rbp, 64
    rt_sigpending rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_set rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    rt_sigpending 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_set rb 256
```
