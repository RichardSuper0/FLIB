# clock_settime

Syscall **227** · kernel `sys_clock_settime` · source [`srcs/227.inc`](../../../srcs/227.inc)

```text
clock_settime which_clock, tp
```

Sets a clock.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `which_clock` | `rdi` | value | `clockid_t` |
| `tp` | `rsi` | pointer | `const struct __kernel_timespec *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    clock_settime 1, p_tp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_tp rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, p_tp
    clock_settime rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_tp rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    clock_settime 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_tp rb 256
```
