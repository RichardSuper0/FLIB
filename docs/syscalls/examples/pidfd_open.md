# pidfd_open

Syscall **434** · kernel `sys_pidfd_open` · source [`srcs/434.inc`](../../../srcs/434.inc)

```text
pidfd_open pid, flags
```

Gets a descriptor for a process.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `pid` | `rdi` | value | `pid_t` |
| `flags` | `rsi` | value | `unsigned int` |

**Returns:** `rax` = new file descriptor, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    pidfd_open 0, 0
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
    mov rbx, 0
    mov rbp, 0
    pidfd_open rbx, rbp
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
    pidfd_open 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
