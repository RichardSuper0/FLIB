# setrlimit

Syscall **160** · kernel `sys_setrlimit` · source [`srcs/160.inc`](../../../srcs/160.inc)

```text
setrlimit resource, rlim
```

Sets a resource limit.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `resource` | `rdi` | value | `RLIMIT_*` |
| `rlim` | `rsi` | pointer | `struct rlimit` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    setrlimit 1, p_rlim
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_rlim rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, p_rlim
    setrlimit rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_rlim rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    setrlimit 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_rlim rb 256
```
