# sched_get_priority_max

Syscall **146** · kernel `sys_sched_get_priority_max` · source [`srcs/146.inc`](../../../srcs/146.inc)

```text
sched_get_priority_max policy
```

Gets the maximum priority of a scheduling policy.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `policy` | `rdi` | value | `int` |

**Returns:** `rax` = maximum priority, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    sched_get_priority_max 1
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
    sched_get_priority_max rbx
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
    sched_get_priority_max 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
