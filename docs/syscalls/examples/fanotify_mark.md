# fanotify_mark

Syscall **301** · kernel `sys_fanotify_mark` · source [`srcs/301.inc`](../../../srcs/301.inc)

```text
fanotify_mark fanotify_fd, flags, mask_1, mask_2, dfd, pathname
```

Adds, removes or modifies a fanotify mark.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `fanotify_fd` | `rdi` | value | `int` |
| `flags` | `rsi` | value | `unsigned int` |
| `mask_1` | `rdx` | value | `unsigned int` |
| `mask_2` | `r10` | value | `unsigned int` |
| `dfd` | `r8` | value | `int` |
| `pathname` | `r9` | pointer | `const char *` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    fanotify_mark 1, 0, 4096, 2, -100, p_pathname
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_pathname db '/tmp/flib_example', 0
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, 0
    mov r12, 4096
    mov r13, 2
    mov r14, -100
    mov r15, p_pathname
    fanotify_mark rbx, rbp, r12, r13, r14, r15
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_pathname db '/tmp/flib_example', 0
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    fanotify_mark 0, 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_pathname db '/tmp/flib_example', 0
```
