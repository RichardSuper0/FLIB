# sched_yield

Syscall **24** · kernel `sys_sched_yield` · source [`srcs/24.inc`](../../../srcs/24.inc)

```text
sched_yield
```

Yields the processor.

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Plain call

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    sched_yield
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
    sched_yield
    mov rbx, rax
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
