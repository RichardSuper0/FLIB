# kexec_file_load

Syscall **320** · kernel `sys_kexec_file_load` · source [`srcs/320.inc`](../../../srcs/320.inc)

```text
kexec_file_load kernel_fd, initrd_fd, cmdline_len, cmdline_ptr, flags
```

Loads a new kernel from files for later execution.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `kernel_fd` | `rdi` | value | `int` |
| `initrd_fd` | `rsi` | value | `int` |
| `cmdline_len` | `rdx` | value | `unsigned long` |
| `cmdline_ptr` | `r10` | pointer | `const char *` |
| `flags` | `r8` | value | `unsigned long` |

**Returns:** `rax` = `0` on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    kexec_file_load 1, 64, 4096, p_cmdline_ptr, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_cmdline_ptr rb 256
```

### 2. Register arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    mov rbx, 1
    mov rbp, 64
    mov r12, 4096
    mov r13, p_cmdline_ptr
    mov r14, 0
    kexec_file_load rbx, rbp, r12, r13, r14
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_cmdline_ptr rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    kexec_file_load 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_cmdline_ptr rb 256
```
