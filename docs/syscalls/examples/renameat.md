# renameat

Syscall **264** · kernel `sys_renameat` · source [`srcs/264.inc`](../../../srcs/264.inc)

```text
renameat olddfd, oldname, newdfd, newname
```

Renames relative to directories.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `olddfd` | `rdi` | value | old directory descriptor |
| `oldname` | `rsi` | pointer | old path |
| `newdfd` | `rdx` | value | new directory descriptor |
| `newname` | `r10` | pointer | new path |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    renameat 1, p_oldname, 4096, p_newname
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_oldname db '/tmp/flib_example', 0
p_newname db '/tmp/flib_example', 0
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, p_oldname
    mov r12, 4096
    mov r13, p_newname
    renameat rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_oldname db '/tmp/flib_example', 0
p_newname db '/tmp/flib_example', 0
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    renameat 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_oldname db '/tmp/flib_example', 0
p_newname db '/tmp/flib_example', 0
```
