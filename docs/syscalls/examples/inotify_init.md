# inotify_init

Syscall **253** · kernel `sys_inotify_init` · source [`srcs/253.inc`](../../../srcs/253.inc)

```text
inotify_init
```

Creates an inotify instance.

**Returns:** `rax` = new file descriptor, or `-errno`.

## Examples

### 1. Plain call

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    inotify_init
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
    inotify_init
    mov rbx, rax
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
```
