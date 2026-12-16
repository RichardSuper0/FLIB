# symlink

Syscall **88** · kernel `sys_symlink` · source [`srcs/88.inc`](../../../srcs/88.inc)

```text
symlink target, linkpath
```

Creates a symbolic link.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `target` | `rdi` | pointer | link contents |
| `linkpath` | `rsi` | pointer | path of the link |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    symlink p_target, p_linkpath
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_target db '/tmp/flib_example', 0
p_linkpath db '/tmp/flib_example', 0
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_target
    mov rbp, p_linkpath
    symlink rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_target db '/tmp/flib_example', 0
p_linkpath db '/tmp/flib_example', 0
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    symlink 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_target db '/tmp/flib_example', 0
p_linkpath db '/tmp/flib_example', 0
```
