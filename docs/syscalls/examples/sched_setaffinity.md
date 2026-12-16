# sched_setaffinity

Syscall **203** · kernel `sys_sched_setaffinity` · source [`srcs/203.inc`](../../../srcs/203.inc)

```text
sched_setaffinity pid, len, user_mask_ptr
```

Sets the CPU affinity mask of a process.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `pid` | `rdi` | value | `pid_t` |
| `len` | `rsi` | value | `unsigned int` |
| `user_mask_ptr` | `rdx` | pointer | `unsigned long *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    sched_setaffinity 0, 64, p_user_mask_ptr
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_user_mask_ptr rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 0
    mov rbp, 64
    mov r12, p_user_mask_ptr
    sched_setaffinity rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_user_mask_ptr rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    sched_setaffinity 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_user_mask_ptr rb 256
```
