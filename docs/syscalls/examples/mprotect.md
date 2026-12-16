# mprotect

Syscall **10** · kernel `sys_mprotect` · source [`srcs/10.inc`](../../../srcs/10.inc)

```text
mprotect addr, length, prot
```

Changes memory protection.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `addr` | `rdi` | pointer | page-aligned address |
| `length` | `rsi` | value | length |
| `prot` | `rdx` | value | `PROT_*` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mprotect p_addr, 4096, 3
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_addr rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_addr
    mov rbp, 4096
    mov r12, 3
    mprotect rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_addr rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mprotect 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_addr rb 256
```
