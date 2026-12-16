# restart_syscall

Syscall **219** · kernel `sys_restart_syscall` · source [`srcs/219.inc`](../../../srcs/219.inc)

```text
restart_syscall
```

Restarts a syscall interrupted by a signal.

**Returns:** `rax` = result of the restarted syscall.

## Examples

### 1. Plain call

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    restart_syscall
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
    restart_syscall
    mov rbx, rax
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
