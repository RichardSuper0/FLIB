# getegid

Syscall **108** · kernel `sys_getegid` · source [`srcs/108.inc`](../../../srcs/108.inc)

```text
getegid
```

Gets the effective group id.

**Returns:** `rax` = the id (never fails).

## Examples

### 1. Plain call

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    getegid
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
    getegid
    mov rbx, rax
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
