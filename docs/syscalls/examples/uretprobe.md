# uretprobe

Syscall **335** · kernel `sys_uretprobe` · source [`srcs/335.inc`](../../../srcs/335.inc)

```text
uretprobe
```

Returns from a uprobe return trampoline.

**Returns:** does not return.

## Examples

### 1. Plain call

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    uretprobe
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
    uretprobe
    mov rbx, rax
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
