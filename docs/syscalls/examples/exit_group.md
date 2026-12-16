# exit_group

Syscall **231** · kernel `sys_exit_group` · source [`srcs/231.inc`](../../../srcs/231.inc)

```text
exit_group code
```

Terminates every thread of the process.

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
    exit_group 1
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
    exit_group rbx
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
    exit_group 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
