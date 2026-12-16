# semctl

Syscall **66** · kernel `sys_semctl` · source [`srcs/66.inc`](../../../srcs/66.inc)

```text
semctl semid, semnum, cmd, arg
```

Controls a semaphore set.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `semid` | `rdi` | value | `int` |
| `semnum` | `rsi` | value | `int` |
| `cmd` | `rdx` | value | `int` |
| `arg` | `r10` | value | `unsigned long` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    semctl 1, 64, 0, 2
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
    mov r12, 0
    mov r13, 2
    semctl rbx, rbp, r12, r13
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
    semctl 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
