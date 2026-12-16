# umount2

Syscall **166** · kernel `sys_umount2` · source [`srcs/166.inc`](../../../srcs/166.inc)

```text
umount2 target, flags
```

Unmounts a filesystem.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `target` | `rdi` | pointer | mount point |
| `flags` | `rsi` | value | `MNT_*` flags |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    umount2 p_target, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_target db '/tmp/flib_example', 0
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_target
    mov rbp, 0
    umount2 rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_target db '/tmp/flib_example', 0
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    umount2 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_target db '/tmp/flib_example', 0
```
