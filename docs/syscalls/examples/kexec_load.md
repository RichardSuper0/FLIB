# kexec_load

Syscall **246** · kernel `sys_kexec_load` · source [`srcs/246.inc`](../../../srcs/246.inc)

```text
kexec_load ent, nr_segments, segments, flags
```

Loads a new kernel for later execution.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `ent` | `rdi` | value | `unsigned long` |
| `nr_segments` | `rsi` | value | `unsigned long` |
| `segments` | `rdx` | pointer | `struct kexec_segment *` |
| `flags` | `r10` | value | `unsigned long` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    kexec_load 1, 64, p_segments, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_segments rb 256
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
    mov r12, p_segments
    mov r13, 0
    kexec_load rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_segments rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    kexec_load 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_segments rb 256
```
