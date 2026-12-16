# shmget

Syscall **29** · kernel `sys_shmget` · source [`srcs/29.inc`](../../../srcs/29.inc)

```text
shmget key, size, shmflg
```

Gets a System V shared memory segment.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `key` | `rdi` | value | key, `0` = `IPC_PRIVATE` |
| `size` | `rsi` | value | segment size |
| `shmflg` | `rdx` | value | flags and permissions |

**Returns:** `rax` = result, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    shmget 1, 64, 4096
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, 64
    mov r12, 4096
    shmget rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    shmget 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
