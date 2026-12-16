# getitimer

Syscall **36** · kernel `sys_getitimer` · source [`srcs/36.inc`](../../../srcs/36.inc)

```text
getitimer which, value
```

Reads an interval timer.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `which` | `rdi` | value | `0` REAL, `1` VIRTUAL, `2` PROF |
| `value` | `rsi` | pointer | `struct itimerval` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    getitimer 1, p_value
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_value rb 256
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
    getitimer rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_value rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    getitimer 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_value rb 256
```
