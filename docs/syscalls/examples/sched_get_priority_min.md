# sched_get_priority_min

Syscall **147** · kernel `sys_sched_get_priority_min` · source [`srcs/147.inc`](../../../srcs/147.inc)

```text
sched_get_priority_min policy
```

Gets the minimum priority of a scheduling policy.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `policy` | `rdi` | value | `int` |

**Returns:** `rax` = minimum priority, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    sched_get_priority_min 1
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
    sched_get_priority_min rbx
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
    sched_get_priority_min 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
