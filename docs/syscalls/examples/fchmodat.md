# fchmodat

Syscall **268** · kernel `sys_fchmodat` · source [`srcs/268.inc`](../../../srcs/268.inc)

```text
fchmodat dfd, file, mode
```

Changes permissions relative to a directory.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `dfd` | `rdi` | value | directory descriptor |
| `file` | `rsi` | pointer | path |
| `mode` | `rdx` | value | permission bits |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    fchmodat -100, p_file, 644o
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_file db '/tmp/flib_example', 0
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, -100
    mov rbp, p_file
    mov r12, 644o
    fchmodat rbx, rbp, r12
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_file db '/tmp/flib_example', 0
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    fchmodat 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_file db '/tmp/flib_example', 0
```
