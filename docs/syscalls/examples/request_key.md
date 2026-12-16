# request_key

Syscall **249** · kernel `sys_request_key` · source [`srcs/249.inc`](../../../srcs/249.inc)

```text
request_key typ, description, callout_info, destringid
```

Requests a key from the kernel keyring.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `typ` | `rdi` | pointer | `const char *` |
| `description` | `rsi` | pointer | `const char *` |
| `callout_info` | `rdx` | pointer | `const char *` |
| `destringid` | `r10` | value | `key_serial_t` |

**Returns:** `rax` = key serial number, or `-errno`.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    request_key p_typ, p_description, p_callout_info, 2
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_typ rb 256
p_description rb 256
p_callout_info rb 256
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
    mov r12, p_callout_info
    mov r13, 2
    request_key rbx, rbp, r12, r13
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_typ rb 256
p_description rb 256
p_callout_info rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    request_key 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_typ rb 256
p_description rb 256
p_callout_info rb 256
```
