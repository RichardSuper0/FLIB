# mknodat

Syscall **259** · kernel `sys_mknodat` · source [`srcs/259.inc`](../../../srcs/259.inc)

```text
mknodat dfd, filename, mode, dev
```

Creates a filesystem node relative to a directory.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `dfd` | `rdi` | value | `int` |
| `filename` | `rsi` | pointer | `const char *` |
| `mode` | `rdx` | value | `umode_t` |
| `dev` | `r10` | value | `unsigned` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mknodat -100, p_filename, 644o, 2
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_filename db '/tmp/flib_example', 0
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, -100
    mov rbp, p_filename
    mov r12, 644o
    mov r13, 2
    mknodat rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_filename db '/tmp/flib_example', 0
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mknodat 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_filename db '/tmp/flib_example', 0
```
