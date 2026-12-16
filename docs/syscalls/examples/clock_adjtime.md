# clock_adjtime

Syscall **305** · kernel `sys_clock_adjtime` · source [`srcs/305.inc`](../../../srcs/305.inc)

```text
clock_adjtime which_clock, tx
```

Tunes a clock.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `which_clock` | `rdi` | value | `clockid_t` |
| `tx` | `rsi` | pointer | `struct __kernel_timex *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    clock_adjtime 1, p_tx
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_tx rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, p_tx
    clock_adjtime rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_tx rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    clock_adjtime 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_tx rb 256
```
