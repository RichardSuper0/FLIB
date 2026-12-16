# linkat

Syscall **265** · kernel `sys_linkat` · source [`srcs/265.inc`](../../../srcs/265.inc)

```text
linkat olddfd, oldname, newdfd, newname, flags
```

Creates a hard link relative to directories.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `olddfd` | `rdi` | value | `int` |
| `oldname` | `rsi` | pointer | `const char *` |
| `newdfd` | `rdx` | value | `int` |
| `newname` | `r10` | pointer | `const char *` |
| `flags` | `r8` | value | `int` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    linkat 1, p_oldname, 4096, p_newname, 0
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
    linkat rbx, rbp, r12, r13, r14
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
    linkat 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_oldname db '/tmp/flib_example', 0
p_newname db '/tmp/flib_example', 0
```
