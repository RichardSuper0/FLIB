# timer_getoverrun

Syscall **225** · kernel `sys_timer_getoverrun` · source [`srcs/225.inc`](../../../srcs/225.inc)

```text
timer_getoverrun timer_id
```

Gets the overrun count of a POSIX timer.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `timer_id` | `rdi` | value | `timer_t` |

**Returns:** `rax` = overrun count, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    timer_getoverrun 1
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
    timer_getoverrun rbx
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
    timer_getoverrun 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
