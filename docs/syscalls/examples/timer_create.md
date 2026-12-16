# timer_create

Syscall **222** · kernel `sys_timer_create` · source [`srcs/222.inc`](../../../srcs/222.inc)

```text
timer_create which_clock, timer_event_spec, created_timer_id
```

Creates a POSIX per-process timer.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `which_clock` | `rdi` | value | `clockid_t` |
| `timer_event_spec` | `rsi` | pointer | `struct sigevent *` |
| `created_timer_id` | `rdx` | pointer | `timer_t *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    timer_create 1, p_timer_event_spec, p_created_timer_id
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_timer_event_spec rb 256
p_created_timer_id rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, p_timer_event_spec
    mov r12, p_created_timer_id
    timer_create rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_timer_event_spec rb 256
p_created_timer_id rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    timer_create 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_timer_event_spec rb 256
p_created_timer_id rb 256
```
