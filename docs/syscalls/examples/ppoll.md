# ppoll

Syscall **271** · kernel `sys_ppoll` · source [`srcs/271.inc`](../../../srcs/271.inc)

```text
ppoll ufds, nfds, tsp, sigmask, sigsetsize
```

`poll` with a timespec and signal mask.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `ufds` | `rdi` | pointer | array of `struct pollfd` |
| `nfds` | `rsi` | value | number of entries |
| `tsp` | `rdx` | pointer | `struct timespec`, `0` = infinite |
| `sigmask` | `r10` | pointer | signal mask, `0` = none |
| `sigsetsize` | `r8` | value | always `8` |

**Returns:** `rax` = number of bytes, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    ppoll p_ufds, 2, p_tsp, p_sigmask, -1
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_ufds rb 256
p_tsp rb 256
p_sigmask rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_ufds
    mov rbp, 2
    mov r12, p_tsp
    mov r13, p_sigmask
    mov r14, -1
    ppoll rbx, rbp, r12, r13, r14
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_ufds rb 256
p_tsp rb 256
p_sigmask rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    ppoll 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_ufds rb 256
p_tsp rb 256
p_sigmask rb 256
```
