# mq_notify

Syscall **244** · kernel `sys_mq_notify` · source [`srcs/244.inc`](../../../srcs/244.inc)

```text
mq_notify mqdes, notification
```

Registers for notification on a POSIX message queue.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `mqdes` | `rdi` | value | `mqd_t` |
| `notification` | `rsi` | pointer | `const struct sigevent *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mq_notify 1, p_notification
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_notification rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, p_notification
    mq_notify rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_notification rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mq_notify 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_notification rb 256
```
