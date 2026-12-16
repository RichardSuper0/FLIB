# setpgid

Syscall **109** · kernel `sys_setpgid` · source [`srcs/109.inc`](../../../srcs/109.inc)

```text
setpgid pid, pgid
```

Sets the process group.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `pid` | `rdi` | value | process, `0` = self |
| `pgid` | `rsi` | value | group, `0` = same as pid |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    setpgid 0, 64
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
    mov rbp, 64
    setpgid rbx, rbp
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
    setpgid 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
