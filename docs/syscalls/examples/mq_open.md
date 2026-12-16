# mq_open

Syscall **240** · kernel `sys_mq_open` · source [`srcs/240.inc`](../../../srcs/240.inc)

```text
mq_open name, oflag, mode, attr
```

Opens a POSIX message queue.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `name` | `rdi` | pointer | `const char *` |
| `oflag` | `rsi` | value | `int` |
| `mode` | `rdx` | value | `umode_t` |
| `attr` | `r10` | pointer | `struct mq_attr *` |

**Returns:** `rax` = new file descriptor, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mq_open p_name, 64, 644o, p_attr
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_name db '/tmp/flib_example', 0
p_attr rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_name
    mov rbp, 64
    mov r12, 644o
    mov r13, p_attr
    mq_open rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_name db '/tmp/flib_example', 0
p_attr rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mq_open 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_name db '/tmp/flib_example', 0
p_attr rb 256
```
