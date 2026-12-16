# shmdt

Syscall **67** · kernel `sys_shmdt` · source [`srcs/67.inc`](../../../srcs/67.inc)

```text
shmdt shmaddr
```

Detaches a shared memory segment.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `shmaddr` | `rdi` | pointer | `char *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    shmdt p_shmaddr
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
    mov rbx, p_shmaddr
    shmdt rbx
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
    shmdt 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_shmaddr rb 256
```
