# exit

Syscall **60** · kernel `sys_exit` · source [`srcs/60.inc`](../../../srcs/60.inc)

```text
exit code
```

Terminates the calling thread.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `code` | `rdi` | value | exit status, omitted = `0` |

**Returns:** does not return.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    exit 1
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
    exit rbx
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
    exit 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
