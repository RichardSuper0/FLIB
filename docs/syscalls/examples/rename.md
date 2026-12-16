# rename

Syscall **82** · kernel `sys_rename` · source [`srcs/82.inc`](../../../srcs/82.inc)

```text
rename old, new
```

Renames a file.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `old` | `rdi` | pointer | old path |
| `new` | `rsi` | pointer | new path |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    rename p_old, p_new
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_old db '/tmp/flib_example', 0
p_new db '/tmp/flib_example', 0
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_old
    mov rbp, p_new
    rename rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_old db '/tmp/flib_example', 0
p_new db '/tmp/flib_example', 0
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    rename 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_old db '/tmp/flib_example', 0
p_new db '/tmp/flib_example', 0
```
