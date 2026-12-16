# perf_event_open

Syscall **298** · kernel `sys_perf_event_open` · source [`srcs/298.inc`](../../../srcs/298.inc)

```text
perf_event_open attr_uptr, pid, cpu, group_fd, flags
```

Opens a performance monitoring event.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `attr_uptr` | `rdi` | pointer | `struct perf_event_attr *` |
| `pid` | `rsi` | value | `pid_t` |
| `cpu` | `rdx` | value | `int` |
| `group_fd` | `r10` | value | `int` |
| `flags` | `r8` | value | `unsigned long` |

**Returns:** `rax` = new file descriptor, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    perf_event_open p_attr_uptr, 0, 4096, 2, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_attr_uptr rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_attr_uptr
    mov rbp, 0
    mov r12, 4096
    mov r13, 2
    mov r14, 0
    perf_event_open rbx, rbp, r12, r13, r14
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_attr_uptr rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    perf_event_open 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_attr_uptr rb 256
```
