# process_vm_writev

Syscall **311** · kernel `sys_process_vm_writev` · source [`srcs/311.inc`](../../../srcs/311.inc)

```text
process_vm_writev pid, lvec, liovcnt, rvec, riovcnt, flags
```

Writes memory of another process.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `pid` | `rdi` | value | `pid_t` |
| `lvec` | `rsi` | pointer | `const struct iovec *` |
| `liovcnt` | `rdx` | value | `unsigned long` |
| `rvec` | `r10` | pointer | `const struct iovec *` |
| `riovcnt` | `r8` | value | `unsigned long` |
| `flags` | `r9` | value | `unsigned long` |

**Returns:** `rax` = number of items or bytes, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    process_vm_writev 0, p_lvec, 4096, p_rvec, -1, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_lvec rb 256
p_rvec rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 0
    mov rbp, p_lvec
    mov r12, 4096
    mov r13, p_rvec
    mov r14, -1
    mov r15, 0
    process_vm_writev rbx, rbp, r12, r13, r14, r15
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_lvec rb 256
p_rvec rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    process_vm_writev 0, 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_lvec rb 256
p_rvec rb 256
```
