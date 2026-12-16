# time

Syscall **201** · kernel `sys_time` · source [`srcs/201.inc`](../../../srcs/201.inc)

```text
time tloc
```

Gets the time in seconds.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `tloc` | `rdi` | pointer | where to store the time, `0` = none |

**Returns:** `rax` = seconds since the epoch.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    time p_tloc
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_tloc rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_tloc
    time rbx
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_tloc rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    time 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_tloc rb 256
```
