# waitid

Syscall **247** · kernel `sys_waitid` · source [`srcs/247.inc`](../../../srcs/247.inc)

```text
waitid which, pid, infop, options, ru
```

Waits for a child process state change.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `which` | `rdi` | value | `int` |
| `pid` | `rsi` | value | `pid_t` |
| `infop` | `rdx` | pointer | `struct siginfo *` |
| `options` | `r10` | value | `int` |
| `ru` | `r8` | pointer | `struct rusage *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    waitid 1, 0, p_infop, 2, p_ru
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_infop rb 256
p_ru rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, 0
    mov r12, p_infop
    mov r13, 2
    mov r14, p_ru
    waitid rbx, rbp, r12, r13, r14
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_infop rb 256
p_ru rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    waitid 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_infop rb 256
p_ru rb 256
```
