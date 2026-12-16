# msgsnd

Syscall **69** · kernel `sys_msgsnd` · source [`srcs/69.inc`](../../../srcs/69.inc)

```text
msgsnd msqid, msgp, msgsz, msgflg
```

Sends a message to a message queue.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `msqid` | `rdi` | value | `int` |
| `msgp` | `rsi` | pointer | `struct msgbuf *` |
| `msgsz` | `rdx` | value | `size_t` |
| `msgflg` | `r10` | value | `int` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    msgsnd 1, p_msgp, 4096, 2
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_msgp rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, p_msgp
    mov r12, 4096
    mov r13, 2
    msgsnd rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_msgp rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    msgsnd 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_msgp rb 256
```
