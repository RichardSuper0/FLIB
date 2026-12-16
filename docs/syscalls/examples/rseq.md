# rseq

Syscall **334** · kernel `sys_rseq` · source [`srcs/334.inc`](../../../srcs/334.inc)

```text
rseq rs, rseq_len, flags, sig
```

Registers a restartable sequence area.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `rs` | `rdi` | pointer | `struct rseq *` |
| `rseq_len` | `rsi` | value | `uint32_t` |
| `flags` | `rdx` | value | `int` |
| `sig` | `r10` | value | `uint32_t` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    rseq p_rs, 64, 0, 15
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_rs rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_rs
    mov rbp, 64
    mov r12, 0
    mov r13, 15
    rseq rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_rs rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    rseq 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_rs rb 256
```
