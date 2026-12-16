# msgrcv

Syscall **70** · kernel `sys_msgrcv` · source [`srcs/70.inc`](../../../srcs/70.inc)

```text
msgrcv msqid, msgp, msgsz, msgtyp, msgflg
```

Receives a message from a message queue.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `msqid` | `rdi` | value | `int` |
| `msgp` | `rsi` | pointer | `struct msgbuf *` |
| `msgsz` | `rdx` | value | `size_t` |
| `msgtyp` | `r10` | value | `long` |
| `msgflg` | `r8` | value | `int` |

**Returns:** `rax` = number of items or bytes, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    msgrcv 1, p_msgp, 4096, 2, -1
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
    mov r14, -1
    msgrcv rbx, rbp, r12, r13, r14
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
    msgrcv 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_msgp rb 256
```
