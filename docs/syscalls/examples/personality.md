# personality

Syscall **135** · kernel `sys_personality` · source [`srcs/135.inc`](../../../srcs/135.inc)

```text
personality personality_arg
```

Sets the process execution domain.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `personality_arg` | `rdi` | value | `unsigned int` |

**Returns:** `rax` = previous personality, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    personality 1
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
    personality rbx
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
    personality 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
