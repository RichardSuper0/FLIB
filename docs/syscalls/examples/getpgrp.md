# getpgrp

Syscall **111** · kernel `sys_getpgrp` · source [`srcs/111.inc`](../../../srcs/111.inc)

```text
getpgrp
```

Gets the process group id.

**Returns:** `rax` = the id (never fails).

## Examples

### 1. Plain call

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    getpgrp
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
    getpgrp
    mov rbx, rax
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
