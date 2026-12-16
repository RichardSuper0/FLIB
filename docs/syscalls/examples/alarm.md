# alarm

Syscall **37** · kernel `sys_alarm` · source [`srcs/37.inc`](../../../srcs/37.inc)

```text
alarm seconds
```

Schedules `SIGALRM`.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `seconds` | `rdi` | value | seconds, `0` cancels |

**Returns:** `rax` = seconds left on the previous alarm.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    alarm 1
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
    alarm rbx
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
    alarm 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
