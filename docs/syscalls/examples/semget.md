# semget

Syscall **64** · kernel `sys_semget` · source [`srcs/64.inc`](../../../srcs/64.inc)

```text
semget key, nsems, semflg
```

Gets a System V semaphore set.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `key` | `rdi` | value | `key_t` |
| `nsems` | `rsi` | value | `int` |
| `semflg` | `rdx` | value | `int` |

**Returns:** `rax` = semaphore set id, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    semget 1, 64, 4096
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
    semget rbx, rbp, r12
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
    semget 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
