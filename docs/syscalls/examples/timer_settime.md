# timer_settime

Syscall **223** · kernel `sys_timer_settime` · source [`srcs/223.inc`](../../../srcs/223.inc)

```text
timer_settime timer_id, flags, new_setting, old_setting
```

Arms or disarms a POSIX timer.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `timer_id` | `rdi` | value | `timer_t` |
| `flags` | `rsi` | value | `int` |
| `new_setting` | `rdx` | pointer | `const struct __kernel_itimerspec *` |
| `old_setting` | `r10` | pointer | `struct __kernel_itimerspec *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    timer_settime 1, 0, p_new_setting, p_old_setting
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_new_setting db '/tmp/flib_example', 0
p_old_setting db '/tmp/flib_example', 0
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
    mov r12, p_new_setting
    mov r13, p_old_setting
    timer_settime rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_new_setting db '/tmp/flib_example', 0
p_old_setting db '/tmp/flib_example', 0
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    timer_settime 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_new_setting db '/tmp/flib_example', 0
p_old_setting db '/tmp/flib_example', 0
```
