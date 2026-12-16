# mq_timedsend

Syscall **242** · kernel `sys_mq_timedsend` · source [`srcs/242.inc`](../../../srcs/242.inc)

```text
mq_timedsend mqdes, msg_ptr, msg_len, msg_prio, abs_timeout
```

Sends a message to a POSIX message queue, with a timeout.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `mqdes` | `rdi` | value | `mqd_t` |
| `msg_ptr` | `rsi` | pointer | `const char *` |
| `msg_len` | `rdx` | value | `size_t` |
| `msg_prio` | `r10` | value | `unsigned int` |
| `abs_timeout` | `r8` | pointer | `const struct __kernel_timespec *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mq_timedsend 1, p_msg_ptr, 4096, 2, p_abs_timeout
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_msg_ptr rb 256
p_abs_timeout rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, p_msg_ptr
    mov r12, 4096
    mov r13, 2
    mov r14, p_abs_timeout
    mq_timedsend rbx, rbp, r12, r13, r14
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_msg_ptr rb 256
p_abs_timeout rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mq_timedsend 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_msg_ptr rb 256
p_abs_timeout rb 256
```
