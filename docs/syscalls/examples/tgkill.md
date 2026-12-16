# tgkill

Syscall **234** · kernel `sys_tgkill` · source [`srcs/234.inc`](../../../srcs/234.inc)

```text
tgkill tgid, tid, sig
```

Sends a signal to a thread of a group.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `tgid` | `rdi` | value | thread group id |
| `tid` | `rsi` | value | thread id |
| `sig` | `rdx` | value | signal number |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    tgkill 1, 64, 15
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
    mov rbp, 64
    mov r12, 15
    tgkill rbx, rbp, r12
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
    tgkill 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
