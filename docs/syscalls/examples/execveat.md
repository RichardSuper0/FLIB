# execveat

Syscall **322** · kernel `sys_execveat` · source [`srcs/322.inc`](../../../srcs/322.inc)

```text
execveat dfd, file, argv, envp, flags
```

Executes a program relative to a directory.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `dfd` | `rdi` | value | directory descriptor |
| `file` | `rsi` | pointer | path |
| `argv` | `rdx` | pointer | arguments |
| `envp` | `r10` | pointer | environment |
| `flags` | `r8` | value | `1000h` = `AT_EMPTY_PATH` |

**Returns:** does not return on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    execveat -100, p_file, p_argv, p_envp, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_file db '/tmp/flib_example', 0
p_argv rb 256
p_envp rb 256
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
    mov r12, p_argv
    mov r13, p_envp
    mov r14, 0
    execveat rbx, rbp, r12, r13, r14
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_file db '/tmp/flib_example', 0
p_argv rb 256
p_envp rb 256
```

### 3. Zero and NULL arguments

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    execveat 0, 0, 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_file db '/tmp/flib_example', 0
p_argv rb 256
p_envp rb 256
```
