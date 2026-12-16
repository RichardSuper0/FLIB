# shmctl

Syscall **31** · kernel `sys_shmctl` · source [`srcs/31.inc`](../../../srcs/31.inc)

```text
shmctl shmid, cmd, buf
```

Controls a shared memory segment.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `shmid` | `rdi` | value | segment id |
| `cmd` | `rsi` | value | `0` IPC_RMID, `2` IPC_STAT |
| `buf` | `rdx` | pointer | `struct shmid_ds` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    shmctl 1, 0, p_buf
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_buf rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, 0
    mov r12, p_buf
    shmctl rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_buf rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    shmctl 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_buf rb 256
```
