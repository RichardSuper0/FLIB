# prlimit64

Syscall **302** · kernel `sys_prlimit64` · source [`srcs/302.inc`](../../../srcs/302.inc)

```text
prlimit64 pid, resource, new_rlim, old_rlim
```

Gets or sets a resource limit of a process.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `pid` | `rdi` | value | process, `0` = self |
| `resource` | `rsi` | value | `RLIMIT_*` |
| `new_rlim` | `rdx` | pointer | new limit, `0` = none |
| `old_rlim` | `r10` | pointer | old limit, `0` = none |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    prlimit64 0, 64, p_new_rlim, p_old_rlim
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_new_rlim db '/tmp/flib_example', 0
p_old_rlim db '/tmp/flib_example', 0
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 0
    mov rbp, 64
    mov r12, p_new_rlim
    mov r13, p_old_rlim
    prlimit64 rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_new_rlim db '/tmp/flib_example', 0
p_old_rlim db '/tmp/flib_example', 0
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    prlimit64 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_new_rlim db '/tmp/flib_example', 0
p_old_rlim db '/tmp/flib_example', 0
```
