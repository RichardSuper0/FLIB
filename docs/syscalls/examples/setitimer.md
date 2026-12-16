# setitimer

Syscall **38** · kernel `sys_setitimer` · source [`srcs/38.inc`](../../../srcs/38.inc)

```text
setitimer which, value, ovalue
```

Sets an interval timer.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `which` | `rdi` | value | `0` REAL, `1` VIRTUAL, `2` PROF |
| `value` | `rsi` | pointer | new `struct itimerval` |
| `ovalue` | `rdx` | pointer | old value, `0` = none |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    setitimer 1, p_value, p_ovalue
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_value rb 256
p_ovalue rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, p_value
    mov r12, p_ovalue
    setitimer rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_value rb 256
p_ovalue rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    setitimer 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_value rb 256
p_ovalue rb 256
```
