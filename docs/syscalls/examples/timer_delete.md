# timer_delete

Syscall **226** · kernel `sys_timer_delete` · source [`srcs/226.inc`](../../../srcs/226.inc)

```text
timer_delete timer_id
```

Deletes a POSIX timer.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `timer_id` | `rdi` | value | `timer_t` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    timer_delete 1
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    timer_delete rbx
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    timer_delete 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
