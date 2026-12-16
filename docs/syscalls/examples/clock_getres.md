# clock_getres

Syscall **229** · kernel `sys_clock_getres` · source [`srcs/229.inc`](../../../srcs/229.inc)

```text
clock_getres clk, tp
```

Gets a clock resolution.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `clk` | `rdi` | value | clock id |
| `tp` | `rsi` | pointer | `struct timespec`, `0` = ignore |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    clock_getres 1, p_tp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_tp rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, p_tp
    clock_getres rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_tp rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    clock_getres 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_tp rb 256
```
