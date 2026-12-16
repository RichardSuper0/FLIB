# process_madvise

Syscall **440** · kernel `sys_process_madvise` · source [`srcs/440.inc`](../../../srcs/440.inc)

```text
process_madvise pidfd, vec, vlen, behavior, flags
```

Gives memory advice for another process.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `pidfd` | `rdi` | value | `int` |
| `vec` | `rsi` | pointer | `const struct iovec *` |
| `vlen` | `rdx` | value | `size_t` |
| `behavior` | `r10` | value | `int` |
| `flags` | `r8` | value | `unsigned int` |

**Returns:** `rax` = number of items or bytes, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    process_madvise 1, p_vec, 4096, 2, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_vec rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, p_vec
    mov r12, 4096
    mov r13, 2
    mov r14, 0
    process_madvise rbx, rbp, r12, r13, r14
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_vec rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    process_madvise 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_vec rb 256
```
