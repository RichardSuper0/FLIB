# rseq_slice_yield

Syscall **471** · kernel `sys_rseq_slice_yield` · source [`srcs/471.inc`](../../../srcs/471.inc)

```text
rseq_slice_yield
```

Yields the CPU when the restartable-sequence time slice is extended.

**Returns:** `rax` = result, or `-errno`.

## Examples

### 1. Plain call

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    rseq_slice_yield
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
    rseq_slice_yield
    mov rbx, rax
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
