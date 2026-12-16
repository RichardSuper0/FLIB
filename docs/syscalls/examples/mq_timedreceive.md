# mq_timedreceive

Syscall **243** · kernel `sys_mq_timedreceive` · source [`srcs/243.inc`](../../../srcs/243.inc)

```text
mq_timedreceive mqdes, msg_ptr, msg_len, msg_prio, abs_timeout
```

Receives a message from a POSIX message queue, with a timeout.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `mqdes` | `rdi` | value | `mqd_t` |
| `msg_ptr` | `rsi` | pointer | `char *` |
| `msg_len` | `rdx` | value | `size_t` |
| `msg_prio` | `r10` | pointer | `unsigned int *` |
| `abs_timeout` | `r8` | pointer | `const struct __kernel_timespec *` |

**Returns:** `rax` = result, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mq_timedreceive 1, p_msg_ptr, 4096, p_msg_prio, p_abs_timeout
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_msg_ptr rb 256
p_msg_prio rb 256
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
    mov r13, p_msg_prio
    mov r14, p_abs_timeout
    mq_timedreceive rbx, rbp, r12, r13, r14
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_msg_ptr rb 256
p_msg_prio rb 256
p_abs_timeout rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mq_timedreceive 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_msg_ptr rb 256
p_msg_prio rb 256
p_abs_timeout rb 256
```
