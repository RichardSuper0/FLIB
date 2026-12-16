# rt_sigreturn

Syscall **15** · kernel `sys_rt_sigreturn` · source [`srcs/15.inc`](../../../srcs/15.inc)

```text
rt_sigreturn
```

Returns from a signal handler (used by `sa_restorer`).

**Returns:** does not return.

## Examples

### 1. Plain call

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    rt_sigreturn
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
    rt_sigreturn
    mov rbx, rax
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
