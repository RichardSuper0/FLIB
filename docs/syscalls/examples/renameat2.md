# renameat2

Syscall **316** · kernel `sys_renameat2` · source [`srcs/316.inc`](../../../srcs/316.inc)

```text
renameat2 olddfd, oldname, newdfd, newname, flags
```

Renames with flags.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `olddfd` | `rdi` | value | old directory descriptor |
| `oldname` | `rsi` | pointer | old path |
| `newdfd` | `rdx` | value | new directory descriptor |
| `newname` | `r10` | pointer | new path |
| `flags` | `r8` | value | `1` NOREPLACE, `2` EXCHANGE |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    renameat2 1, p_oldname, 4096, p_newname, 0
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
    mov r14, 0
    renameat2 rbx, rbp, r12, r13, r14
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
    renameat2 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_oldname db '/tmp/flib_example', 0
p_newname db '/tmp/flib_example', 0
```
