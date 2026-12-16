# pkey_mprotect

Syscall **329** · kernel `sys_pkey_mprotect` · source [`srcs/329.inc`](../../../srcs/329.inc)

```text
pkey_mprotect start, len, prot, pkey
```

Changes memory protection with a protection key.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `start` | `rdi` | value | `unsigned long` |
| `len` | `rsi` | value | `size_t` |
| `prot` | `rdx` | value | `unsigned long` |
| `pkey` | `r10` | value | `int` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    pkey_mprotect 1, 64, 3, 2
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
    mov r12, 3
    mov r13, 2
    pkey_mprotect rbx, rbp, r12, r13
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
    pkey_mprotect 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
