# setdomainname

Syscall **171** · kernel `sys_setdomainname` · source [`srcs/171.inc`](../../../srcs/171.inc)

```text
setdomainname name, len
```

Sets the NIS domain name.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `name` | `rdi` | pointer | `char *` |
| `len` | `rsi` | value | `int` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    setdomainname p_name, 64
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_name db '/tmp/flib_example', 0
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_name
    mov rbp, 64
    setdomainname rbx, rbp
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_name db '/tmp/flib_example', 0
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    setdomainname 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_name db '/tmp/flib_example', 0
```
