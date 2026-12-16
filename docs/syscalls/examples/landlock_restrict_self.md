# landlock_restrict_self

Syscall **446** · kernel `sys_landlock_restrict_self` · source [`srcs/446.inc`](../../../srcs/446.inc)

```text
landlock_restrict_self ruleset_fd, flags
```

Enforces a Landlock ruleset on the thread.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `ruleset_fd` | `rdi` | value | `int` |
| `flags` | `rsi` | value | `__u32` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    landlock_restrict_self 1, 0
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
    mov rbp, 0
    landlock_restrict_self rbx, rbp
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
    landlock_restrict_self 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
