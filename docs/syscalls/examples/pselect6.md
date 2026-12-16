# pselect6

Syscall **270** · kernel `sys_pselect6` · source [`srcs/270.inc`](../../../srcs/270.inc)

```text
pselect6 n, inp, outp, exp, tsp, sig
```

`select` with a timespec and signal mask.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `n` | `rdi` | value | highest descriptor + 1 |
| `inp` | `rsi` | pointer | read set |
| `outp` | `rdx` | pointer | write set |
| `exp` | `r10` | pointer | except set |
| `tsp` | `r8` | pointer | `struct timespec` |
| `sig` | `r9` | pointer | sigmask argument |

**Returns:** `rax` = number of bytes, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    pselect6 1, p_inp, p_outp, p_exp, p_tsp, p_sig
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_inp rb 256
p_outp rb 256
p_exp rb 256
p_tsp rb 256
p_sig rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, p_inp
    mov r12, p_outp
    mov r13, p_exp
    mov r14, p_tsp
    mov r15, p_sig
    pselect6 rbx, rbp, r12, r13, r14, r15
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_inp rb 256
p_outp rb 256
p_exp rb 256
p_tsp rb 256
p_sig rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    pselect6 0, 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_inp rb 256
p_outp rb 256
p_exp rb 256
p_tsp rb 256
p_sig rb 256
```
