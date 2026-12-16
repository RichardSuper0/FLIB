# pwritev2

Syscall **328** · kernel `sys_pwritev2` · source [`srcs/328.inc`](../../../srcs/328.inc)

```text
pwritev2 fd, vec, vlen, pos_l, pos_h, flags
```

Vectored write at an offset, with flags.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | `unsigned long` |
| `vec` | `rsi` | pointer | `const struct iovec *` |
| `vlen` | `rdx` | value | `unsigned long` |
| `pos_l` | `r10` | value | `unsigned long` |
| `pos_h` | `r8` | value | `unsigned long` |
| `flags` | `r9` | value | `rwf_t` |

**Returns:** `rax` = number of items or bytes, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    pwritev2 3, p_vec, 4096, 2, -1, 0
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
    mov rbx, 3
    mov rbp, p_vec
    mov r12, 4096
    mov r13, 2
    mov r14, -1
    mov r15, 0
    pwritev2 rbx, rbp, r12, r13, r14, r15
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
    pwritev2 0, 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_vec rb 256
```
