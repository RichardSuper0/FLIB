# add_key

Syscall **248** · kernel `sys_add_key` · source [`srcs/248.inc`](../../../srcs/248.inc)

```text
add_key typ, description, payload, plen, destringid
```

Adds a key to the kernel keyring.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `typ` | `rdi` | pointer | `const char *` |
| `description` | `rsi` | pointer | `const char *` |
| `payload` | `rdx` | pointer | `const void *` |
| `plen` | `r10` | value | `size_t` |
| `destringid` | `r8` | value | `key_serial_t` |

**Returns:** `rax` = key serial number, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    add_key p_typ, p_description, p_payload, 2, -1
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_typ rb 256
p_description rb 256
p_payload rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, p_typ
    mov rbp, p_description
    mov r12, p_payload
    mov r13, 2
    mov r14, -1
    add_key rbx, rbp, r12, r13, r14
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_typ rb 256
p_description rb 256
p_payload rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    add_key 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_typ rb 256
p_description rb 256
p_payload rb 256
```
