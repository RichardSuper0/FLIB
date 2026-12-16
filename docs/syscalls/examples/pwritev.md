# pwritev

Syscall **296** · kernel `sys_pwritev` · source [`srcs/296.inc`](../../../srcs/296.inc)

```text
pwritev fd, vec, vlen, pos_l, pos_h
```

Vectored write at an offset.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fd` | `rdi` | value | `unsigned long` |
| `vec` | `rsi` | pointer | `const struct iovec *` |
| `vlen` | `rdx` | value | `unsigned long` |
| `pos_l` | `r10` | value | `unsigned long` |
| `pos_h` | `r8` | value | `unsigned long` |

**Returns:** `rax` = number of items or bytes, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    pwritev 3, p_vec, 4096, 2, -1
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
    pwritev rbx, rbp, r12, r13, r14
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
    pwritev 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_vec rb 256
```
