# shmat

Syscall **30** · kernel `sys_shmat` · source [`srcs/30.inc`](../../../srcs/30.inc)

```text
shmat shmid, shmaddr, shmflg
```

Attaches a shared memory segment.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `shmid` | `rdi` | value | segment id |
| `shmaddr` | `rsi` | pointer | address, `0` = kernel chooses |
| `shmflg` | `rdx` | value | flags |

**Returns:** `rax` = address, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    shmat 1, p_shmaddr, 4096
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_shmaddr rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, p_shmaddr
    mov r12, 4096
    shmat rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_shmaddr rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    shmat 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_shmaddr rb 256
```
