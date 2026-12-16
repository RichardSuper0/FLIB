# print

Syscall **1** · kernel `sys_write` · source [`srcs/1.inc`](../../../srcs/1.inc)

```text
print fd, msg, len
```

Writes to a file descriptor. With extra msg, len pairs it switches to printv automatically.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | file descriptor |
| `msg` | `rsi` | pointer | source buffer |
| `len` | `rdx` | value | bytes to write |

**Returns:** `rax` = number of bytes written, or `-errno`.

## Examples

### 1. Plain call

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    print 1, msg, msg_len
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_msg rb 256
```

### 2. Register file descriptor and length

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov r12, msg_len
    print rbx, msg, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_msg rb 256
```

### 3. Vectored form (two messages, automatic writev)

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    print 1, msg, msg_len, buf, 4
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_msg rb 256
```
