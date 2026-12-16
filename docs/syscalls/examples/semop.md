# semop

Syscall **65** · kernel `sys_semop` · source [`srcs/65.inc`](../../../srcs/65.inc)

```text
semop semid, sops, nsops
```

Performs operations on a semaphore set.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `semid` | `rdi` | value | `int` |
| `sops` | `rsi` | pointer | `struct sembuf *` |
| `nsops` | `rdx` | value | `unsigned` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    semop 1, p_sops, 4096
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_sops rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, p_sops
    mov r12, 4096
    semop rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_sops rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    semop 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_sops rb 256
```
