# symlinkat

Syscall **266** · kernel `sys_symlinkat` · source [`srcs/266.inc`](../../../srcs/266.inc)

```text
symlinkat oldname, newdfd, newname
```

Creates a symbolic link relative to a directory.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `oldname` | `rdi` | pointer | `const char *` |
| `newdfd` | `rsi` | value | `int` |
| `newname` | `rdx` | pointer | `const char *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    symlinkat p_oldname, 64, p_newname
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
    mov rbx, p_oldname
    mov rbp, 64
    mov r12, p_newname
    symlinkat rbx, rbp, r12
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
    symlinkat 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_oldname db '/tmp/flib_example', 0
p_newname db '/tmp/flib_example', 0
```
