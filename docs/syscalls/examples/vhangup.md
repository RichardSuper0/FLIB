# vhangup

Syscall **153** · kernel `sys_vhangup` · source [`srcs/153.inc`](../../../srcs/153.inc)

```text
vhangup
```

Simulates a hangup on the current terminal.

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Plain call

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    vhangup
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
    vhangup
    mov rbx, rax
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
