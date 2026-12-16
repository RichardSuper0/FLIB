# execve

Syscall **59** · kernel `sys_execve` · source [`srcs/59.inc`](../../../srcs/59.inc)

```text
execve file, argv, envp
```

Executes a program.

| Parameter | Register | Kind | Type / meaning |
| :--- | :--- | :--- | :--- |
| `file` | `rdi` | pointer | path of the program |
| `argv` | `rsi` | pointer | NULL-terminated argument pointers |
| `envp` | `rdx` | pointer | NULL-terminated environment pointers |

**Returns:** does not return on success, `-errno` on failure.

## Examples

### 1. Constants and labels

```fasm
format ELF64 executable 3
entry start

include 'std.inc'

segment readable executable

start:
    execve p_file, p_argv, p_envp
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
    mov rbx, p_file
    mov rbp, p_argv
    mov r12, p_envp
    execve rbx, rbp, r12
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
    execve 0, 0, 0
    exit

segment readable writeable
msg db 'Hello, FLIB!', 10
msg_len = $ - msg
buf rb 256
p_file db '/tmp/flib_example', 0
p_argv rb 256
p_envp rb 256
```
