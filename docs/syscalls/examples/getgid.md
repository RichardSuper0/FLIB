# getgid

Syscall **104** · kernel `sys_getgid` · source [`srcs/104.inc`](../../../srcs/104.inc)

```text
getgid
```

Gets the real group id.

**Returns:** `rax` = the id (never fails).

## Examples

### 1. Plain call

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    getgid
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
    getgid
    mov rbx, rax
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
