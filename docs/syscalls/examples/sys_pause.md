# sys_pause

Syscall **34** · kernel `sys_sys_pause` · source [`srcs/34.inc`](../../../srcs/34.inc)

```text
sys_pause
```

Waits for a signal.

**Returns:** `rax` = `-EINTR` after a signal handler runs.

## Examples

### 1. Plain call

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    sys_pause
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```

### 2. Keep the result in rbx

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    sys_pause
    mov rbx, rax
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
