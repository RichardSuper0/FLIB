# sched_getaffinity

Syscall **204** · kernel `sys_sched_getaffinity` · source [`srcs/204.inc`](../../../srcs/204.inc)

```text
sched_getaffinity pid, len, user_mask_ptr
```

Gets the CPU affinity mask of a process.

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
    sched_getaffinity 0, 64, p_user_mask_ptr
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
    sched_getaffinity rbx, rbp, r12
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
    sched_getaffinity 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_user_mask_ptr rb 256
```
