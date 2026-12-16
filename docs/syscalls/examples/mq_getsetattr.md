# mq_getsetattr

Syscall **245** · kernel `sys_mq_getsetattr` · source [`srcs/245.inc`](../../../srcs/245.inc)

```text
mq_getsetattr mqdes, mqstat, omqstat
```

Gets or sets the attributes of a POSIX message queue.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `mqdes` | `rdi` | value | `mqd_t` |
| `mqstat` | `rsi` | pointer | `const struct mq_attr *` |
| `omqstat` | `rdx` | pointer | `struct mq_attr *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mq_getsetattr 1, p_mqstat, p_omqstat
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_mqstat rb 256
p_omqstat rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, p_mqstat
    mov r12, p_omqstat
    mq_getsetattr rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_mqstat rb 256
p_omqstat rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mq_getsetattr 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_mqstat rb 256
p_omqstat rb 256
```
