# FLIB syscall documentation

Version **1.0.0** (generation 1, version 0, patch 0). Every syscall of Linux **7.3** for x86-64 is one macro here, with one file of examples per macro.

- Overview: [about.md](../about.md)
- Technical reference: [flib.md](../flib.md)
- Each syscall below links to its own file with three or more complete, assemblable examples.

## Index

| Number | Macro | Signature | Description |
| :--- | :--- | :--- | :--- |
| 0 | [`read`](examples/read.md) | `read fd, buf, len` | Reads from a file descriptor. With extra buf, len pairs it switches to readv automatically. |
| 1 | [`print`](examples/print.md) | `print fd, msg, len` | Writes to a file descriptor. With extra msg, len pairs it switches to printv automatically. |
| 2 | [`open`](examples/open.md) | `open file, flags, mode` | Opens a file. |
| 3 | [`close`](examples/close.md) | `close fd` | Closes a file descriptor. |
| 4 | [`stat`](examples/stat.md) | `stat file, buf` | Gets file status by path. |
| 5 | [`fstat`](examples/fstat.md) | `fstat fd, buf` | Gets file status by descriptor. |
| 6 | [`lstat`](examples/lstat.md) | `lstat file, buf` | Gets file status without following a final symlink. |
| 7 | [`poll`](examples/poll.md) | `poll fds, nfds, timeout` | Waits for events on file descriptors. |
| 8 | [`lseek`](examples/lseek.md) | `lseek fd, offset, whence` | Repositions the file offset. |
| 9 | [`mmap`](examples/mmap.md) | `mmap addr, length, prot, flags, fd, offset` | Maps memory. |
| 10 | [`mprotect`](examples/mprotect.md) | `mprotect addr, length, prot` | Changes memory protection. |
| 11 | [`munmap`](examples/munmap.md) | `munmap addr, length` | Unmaps memory. |
| 12 | [`brk`](examples/brk.md) | `brk addr` | Sets or queries the program break. |
| 13 | [`rt_sigaction`](examples/rt_sigaction.md) | `rt_sigaction sig, act, oact, sigsetsize` | Installs a signal handler. |
| 14 | [`rt_sigprocmask`](examples/rt_sigprocmask.md) | `rt_sigprocmask how, set, oset, sigsetsize` | Examines or changes the blocked signals. |
| 15 | [`rt_sigreturn`](examples/rt_sigreturn.md) | `rt_sigreturn` | Returns from a signal handler (used by `sa_restorer`). |
| 16 | [`ioctl`](examples/ioctl.md) | `ioctl fd, cmd, arg` | Device control. |
| 17 | [`pread64`](examples/pread64.md) | `pread64 fd, buf, count, offset` | Reads at an offset without moving the file position. |
| 18 | [`pwrite64`](examples/pwrite64.md) | `pwrite64 fd, buf, count, offset` | Writes at an offset without moving the file position. |
| 19 | [`readv`](examples/readv.md) | `readv fd, buf1, len1` | Vectored read. Pushes one iovec per buf, len pair on the stack, in the given order. |
| 20 | [`printv`](examples/printv.md) | `printv fd, msg1, len1` | Vectored write. Pushes one iovec per msg, len pair on the stack, in the given order. |
| 21 | [`access`](examples/access.md) | `access file, mode` | Checks file permissions. |
| 22 | [`pipe`](examples/pipe.md) | `pipe fds` | Creates a pipe. |
| 23 | [`select`](examples/select.md) | `select nfds, readfds, writefds, exceptfds, timeout` | Synchronous I/O multiplexing. |
| 24 | [`sched_yield`](examples/sched_yield.md) | `sched_yield` | Yields the processor. |
| 25 | [`mremap`](examples/mremap.md) | `mremap addr, old_len, new_len, flags, new_addr` | Resizes or moves a mapping. |
| 26 | [`msync`](examples/msync.md) | `msync addr, length, flags` | Synchronizes a mapping with its file. |
| 27 | [`mincore`](examples/mincore.md) | `mincore addr, length, vec` | Reports which pages are resident. |
| 28 | [`madvise`](examples/madvise.md) | `madvise addr, length, advice` | Gives advice about memory use. |
| 29 | [`shmget`](examples/shmget.md) | `shmget key, size, shmflg` | Gets a System V shared memory segment. |
| 30 | [`shmat`](examples/shmat.md) | `shmat shmid, shmaddr, shmflg` | Attaches a shared memory segment. |
| 31 | [`shmctl`](examples/shmctl.md) | `shmctl shmid, cmd, buf` | Controls a shared memory segment. |
| 32 | [`dup`](examples/dup.md) | `dup fd` | Duplicates a descriptor. |
| 33 | [`dup2`](examples/dup2.md) | `dup2 oldfd, newfd` | Duplicates a descriptor onto a given number. |
| 34 | [`sys_pause`](examples/sys_pause.md) | `sys_pause` | Waits for a signal. |
| 35 | [`nanosleep`](examples/nanosleep.md) | `nanosleep req, rem` | Sleeps with nanosecond resolution. |
| 36 | [`getitimer`](examples/getitimer.md) | `getitimer which, value` | Reads an interval timer. |
| 37 | [`alarm`](examples/alarm.md) | `alarm seconds` | Schedules `SIGALRM`. |
| 38 | [`setitimer`](examples/setitimer.md) | `setitimer which, value, ovalue` | Sets an interval timer. |
| 39 | [`getpid`](examples/getpid.md) | `getpid` | Gets the process id. |
| 40 | [`sendfile`](examples/sendfile.md) | `sendfile out_fd, in_fd, offset, count` | Copies data between descriptors inside the kernel. |
| 41 | [`socket`](examples/socket.md) | `socket family, type, protocol` | Creates a socket. |
| 42 | [`connect`](examples/connect.md) | `connect fd, addr, addrlen` | Connects a socket. |
| 43 | [`accept`](examples/accept.md) | `accept fd, addr, addrlen` | Accepts a connection. |
| 44 | [`sendto`](examples/sendto.md) | `sendto fd, buf, len, flags, addr, addrlen` | Sends a message on a socket. |
| 45 | [`recvfrom`](examples/recvfrom.md) | `recvfrom fd, buf, len, flags, addr, addrlen` | Receives a message from a socket. |
| 46 | [`sendmsg`](examples/sendmsg.md) | `sendmsg fd, msg, flags` | Sends a message using `msghdr`. |
| 47 | [`recvmsg`](examples/recvmsg.md) | `recvmsg fd, msg, flags` | Receives a message using `msghdr`. |
| 48 | [`shutdown`](examples/shutdown.md) | `shutdown fd, how` | Shuts down part of a connection. |
| 49 | [`bind`](examples/bind.md) | `bind fd, addr, addrlen` | Binds a socket to an address. |
| 50 | [`listen`](examples/listen.md) | `listen fd, backlog` | Marks a socket as passive. |
| 51 | [`getsockname`](examples/getsockname.md) | `getsockname fd, addr, addrlen` | Gets the local address. |
| 52 | [`getpeername`](examples/getpeername.md) | `getpeername fd, addr, addrlen` | Gets the peer address. |
| 53 | [`socketpair`](examples/socketpair.md) | `socketpair family, type, protocol, sv` | Creates a pair of connected sockets. |
| 54 | [`setsockopt`](examples/setsockopt.md) | `setsockopt fd, level, optname, optval, optlen` | Sets a socket option. |
| 55 | [`getsockopt`](examples/getsockopt.md) | `getsockopt fd, level, optname, optval, optlen` | Gets a socket option. |
| 56 | [`clone`](examples/clone.md) | `clone flags, stack, ptid, ctid, tls` | Creates a child process or thread. |
| 57 | [`fork`](examples/fork.md) | `fork` | Creates a child process. |
| 58 | [`vfork`](examples/vfork.md) | `vfork` | Creates a child that shares memory until it execs or exits. |
| 59 | [`execve`](examples/execve.md) | `execve file, argv, envp` | Executes a program. |
| 60 | [`exit`](examples/exit.md) | `exit code` | Terminates the calling thread. |
| 61 | [`wait4`](examples/wait4.md) | `wait4 pid, stat_addr, options, ru` | Waits for a child process. |
| 62 | [`kill`](examples/kill.md) | `kill pid, sig` | Sends a signal. |
| 63 | [`uname`](examples/uname.md) | `uname buf` | Gets system information. |
| 64 | [`semget`](examples/semget.md) | `semget key, nsems, semflg` | Gets a System V semaphore set. |
| 65 | [`semop`](examples/semop.md) | `semop semid, sops, nsops` | Performs operations on a semaphore set. |
| 66 | [`semctl`](examples/semctl.md) | `semctl semid, semnum, cmd, arg` | Controls a semaphore set. |
| 67 | [`shmdt`](examples/shmdt.md) | `shmdt shmaddr` | Detaches a shared memory segment. |
| 68 | [`msgget`](examples/msgget.md) | `msgget key, msgflg` | Gets a System V message queue. |
| 69 | [`msgsnd`](examples/msgsnd.md) | `msgsnd msqid, msgp, msgsz, msgflg` | Sends a message to a message queue. |
| 70 | [`msgrcv`](examples/msgrcv.md) | `msgrcv msqid, msgp, msgsz, msgtyp, msgflg` | Receives a message from a message queue. |
| 71 | [`msgctl`](examples/msgctl.md) | `msgctl msqid, cmd, buf` | Controls a message queue. |
| 72 | [`fcntl`](examples/fcntl.md) | `fcntl fd, cmd, arg` | Manipulates a descriptor. |
| 73 | [`flock`](examples/flock.md) | `flock fd, cmd` | Applies an advisory lock. |
| 74 | [`fsync`](examples/fsync.md) | `fsync fd` | Flushes a file to storage. |
| 75 | [`fdatasync`](examples/fdatasync.md) | `fdatasync fd` | Flushes file data to storage. |
| 76 | [`truncate`](examples/truncate.md) | `truncate path, length` | Truncates a file by path. |
| 77 | [`ftruncate`](examples/ftruncate.md) | `ftruncate fd, length` | Truncates a file by descriptor. |
| 78 | [`getdents`](examples/getdents.md) | `getdents fd, dirent, count` | Reads directory entries (legacy format). |
| 79 | [`getcwd`](examples/getcwd.md) | `getcwd buf, size` | Gets the current directory. |
| 80 | [`chdir`](examples/chdir.md) | `chdir path` | Changes the current directory. |
| 81 | [`fchdir`](examples/fchdir.md) | `fchdir fd` | Changes the current directory by descriptor. |
| 82 | [`rename`](examples/rename.md) | `rename old, new` | Renames a file. |
| 83 | [`mkdir`](examples/mkdir.md) | `mkdir path, mode` | Creates a directory. |
| 84 | [`rmdir`](examples/rmdir.md) | `rmdir path` | Removes an empty directory. |
| 85 | [`creat`](examples/creat.md) | `creat path, mode` | Creates or truncates a file. |
| 86 | [`link`](examples/link.md) | `link old, new` | Creates a hard link. |
| 87 | [`unlink`](examples/unlink.md) | `unlink path` | Removes a name. |
| 88 | [`symlink`](examples/symlink.md) | `symlink target, linkpath` | Creates a symbolic link. |
| 89 | [`readlink`](examples/readlink.md) | `readlink path, buf, bufsiz` | Reads a symbolic link. |
| 90 | [`chmod`](examples/chmod.md) | `chmod file, mode` | Changes permissions by path. |
| 91 | [`fchmod`](examples/fchmod.md) | `fchmod fd, mode` | Changes permissions by descriptor. |
| 92 | [`chown`](examples/chown.md) | `chown file, user, group` | Changes ownership by path. |
| 93 | [`fchown`](examples/fchown.md) | `fchown fd, user, group` | Changes ownership by descriptor. |
| 94 | [`lchown`](examples/lchown.md) | `lchown file, user, group` | Changes ownership without following a final symlink. |
| 95 | [`umask`](examples/umask.md) | `umask mask` | Sets the file creation mask. |
| 96 | [`gettimeofday`](examples/gettimeofday.md) | `gettimeofday tv, tz` | Gets the time of day. |
| 97 | [`getrlimit`](examples/getrlimit.md) | `getrlimit resource, rlim` | Gets a resource limit. |
| 98 | [`getrusage`](examples/getrusage.md) | `getrusage who, ru` | Gets resource usage. |
| 99 | [`sysinfo`](examples/sysinfo.md) | `sysinfo info` | Gets system statistics. |
| 100 | [`sys_times`](examples/sys_times.md) | `sys_times tbuf` | Gets process times. |
| 101 | [`ptrace`](examples/ptrace.md) | `ptrace request, pid, addr, data` | Traces a process. |
| 102 | [`getuid`](examples/getuid.md) | `getuid` | Gets the real user id. |
| 103 | [`syslog`](examples/syslog.md) | `syslog type, buf, len` | Reads the kernel log. |
| 104 | [`getgid`](examples/getgid.md) | `getgid` | Gets the real group id. |
| 105 | [`setuid`](examples/setuid.md) | `setuid uid` | Sets the user id. |
| 106 | [`setgid`](examples/setgid.md) | `setgid gid` | Sets the group id. |
| 107 | [`geteuid`](examples/geteuid.md) | `geteuid` | Gets the effective user id. |
| 108 | [`getegid`](examples/getegid.md) | `getegid` | Gets the effective group id. |
| 109 | [`setpgid`](examples/setpgid.md) | `setpgid pid, pgid` | Sets the process group. |
| 110 | [`getppid`](examples/getppid.md) | `getppid` | Gets the parent process id. |
| 111 | [`getpgrp`](examples/getpgrp.md) | `getpgrp` | Gets the process group id. |
| 112 | [`setsid`](examples/setsid.md) | `setsid` | Creates a new session. |
| 113 | [`setreuid`](examples/setreuid.md) | `setreuid ruid, euid` | Sets real and effective user ids. |
| 114 | [`setregid`](examples/setregid.md) | `setregid rgid, egid` | Sets real and effective group ids. |
| 115 | [`getgroups`](examples/getgroups.md) | `getgroups gidsetsize, grouplist` | Gets the supplementary group list. |
| 116 | [`setgroups`](examples/setgroups.md) | `setgroups gidsetsize, grouplist` | Sets the supplementary group list. |
| 117 | [`setresuid`](examples/setresuid.md) | `setresuid ruid, euid, suid` | Sets the real, effective and saved user ids. |
| 118 | [`getresuid`](examples/getresuid.md) | `getresuid ruid, euid, suid` | Gets the real, effective and saved user ids. |
| 119 | [`setresgid`](examples/setresgid.md) | `setresgid rgid, egid, sgid` | Sets the real, effective and saved group ids. |
| 120 | [`getresgid`](examples/getresgid.md) | `getresgid rgid, egid, sgid` | Gets the real, effective and saved group ids. |
| 121 | [`getpgid`](examples/getpgid.md) | `getpgid pid` | Gets a process group id. |
| 122 | [`setfsuid`](examples/setfsuid.md) | `setfsuid uid` | Sets the filesystem user id. |
| 123 | [`setfsgid`](examples/setfsgid.md) | `setfsgid gid` | Sets the filesystem group id. |
| 124 | [`getsid`](examples/getsid.md) | `getsid pid` | Gets a session id. |
| 125 | [`capget`](examples/capget.md) | `capget header, dataptr` | Gets the capabilities of a process. |
| 126 | [`capset`](examples/capset.md) | `capset header, dat` | Sets the capabilities of the calling process. |
| 127 | [`rt_sigpending`](examples/rt_sigpending.md) | `rt_sigpending set, sigsetsize` | Gets the set of pending signals. |
| 128 | [`rt_sigtimedwait`](examples/rt_sigtimedwait.md) | `rt_sigtimedwait uthese, uinfo, uts, sigsetsize` | Waits for a signal from a set, with a timeout. |
| 129 | [`rt_sigqueueinfo`](examples/rt_sigqueueinfo.md) | `rt_sigqueueinfo pid, sig, uinfo` | Queues a signal with data to a process. |
| 130 | [`rt_sigsuspend`](examples/rt_sigsuspend.md) | `rt_sigsuspend unewset, sigsetsize` | Replaces the signal mask and waits for a signal. |
| 131 | [`sigaltstack`](examples/sigaltstack.md) | `sigaltstack uss, uoss` | Sets or gets the alternate signal stack. |
| 132 | [`utime`](examples/utime.md) | `utime filename, tms` | Changes the access and modification times of a file (legacy). |
| 133 | [`mknod`](examples/mknod.md) | `mknod filename, mode, dev` | Creates a filesystem node. |
| 135 | [`personality`](examples/personality.md) | `personality personality_arg` | Sets the process execution domain. |
| 136 | [`ustat`](examples/ustat.md) | `ustat dev, ubuf` | Gets filesystem statistics by device (obsolete). |
| 137 | [`statfs`](examples/statfs.md) | `statfs path, buf` | Gets filesystem statistics by path. |
| 138 | [`fstatfs`](examples/fstatfs.md) | `fstatfs fd, buf` | Gets filesystem statistics by descriptor. |
| 139 | [`sysfs`](examples/sysfs.md) | `sysfs option, arg1, arg2` | Gets filesystem type information. |
| 140 | [`getpriority`](examples/getpriority.md) | `getpriority which, who` | Gets a scheduling priority. |
| 141 | [`setpriority`](examples/setpriority.md) | `setpriority which, who, niceval` | Sets a scheduling priority. |
| 142 | [`sched_setparam`](examples/sched_setparam.md) | `sched_setparam pid, param` | Sets the scheduling parameters of a process. |
| 143 | [`sched_getparam`](examples/sched_getparam.md) | `sched_getparam pid, param` | Gets the scheduling parameters of a process. |
| 144 | [`sched_setscheduler`](examples/sched_setscheduler.md) | `sched_setscheduler pid, policy, param` | Sets the scheduling policy and parameters of a process. |
| 145 | [`sched_getscheduler`](examples/sched_getscheduler.md) | `sched_getscheduler pid` | Gets the scheduling policy of a process. |
| 146 | [`sched_get_priority_max`](examples/sched_get_priority_max.md) | `sched_get_priority_max policy` | Gets the maximum priority of a scheduling policy. |
| 147 | [`sched_get_priority_min`](examples/sched_get_priority_min.md) | `sched_get_priority_min policy` | Gets the minimum priority of a scheduling policy. |
| 148 | [`sched_rr_get_interval`](examples/sched_rr_get_interval.md) | `sched_rr_get_interval pid, interval` | Gets the round-robin time quantum of a process. |
| 149 | [`mlock`](examples/mlock.md) | `mlock start, len` | Locks pages in memory. |
| 150 | [`munlock`](examples/munlock.md) | `munlock start, len` | Unlocks pages in memory. |
| 151 | [`mlockall`](examples/mlockall.md) | `mlockall flags` | Locks all pages of the process in memory. |
| 152 | [`munlockall`](examples/munlockall.md) | `munlockall` | Unlocks all pages of the process. |
| 153 | [`vhangup`](examples/vhangup.md) | `vhangup` | Simulates a hangup on the current terminal. |
| 154 | [`modify_ldt`](examples/modify_ldt.md) | `modify_ldt func, uptr, bytecount` | Reads or writes the local descriptor table. |
| 155 | [`pivot_root`](examples/pivot_root.md) | `pivot_root new_root, put_old` | Changes the root filesystem. |
| 157 | [`prctl`](examples/prctl.md) | `prctl option, arg2, arg3, arg4, arg5` | Process control. |
| 158 | [`arch_prctl`](examples/arch_prctl.md) | `arch_prctl code, addr` | Sets architecture-specific thread state. |
| 159 | [`adjtimex`](examples/adjtimex.md) | `adjtimex txc_p` | Tunes the kernel clock. |
| 160 | [`setrlimit`](examples/setrlimit.md) | `setrlimit resource, rlim` | Sets a resource limit. |
| 161 | [`chroot`](examples/chroot.md) | `chroot path` | Changes the root directory. |
| 162 | [`sync`](examples/sync.md) | `sync` | Flushes all filesystems. |
| 163 | [`acct`](examples/acct.md) | `acct name` | Enables or disables process accounting. |
| 164 | [`settimeofday`](examples/settimeofday.md) | `settimeofday tv, tz` | Sets the time of day. |
| 165 | [`mount`](examples/mount.md) | `mount dev_name, dir_name, type, flags, data` | Mounts a filesystem. |
| 166 | [`umount2`](examples/umount2.md) | `umount2 target, flags` | Unmounts a filesystem. |
| 167 | [`swapon`](examples/swapon.md) | `swapon specialfile, swap_flags` | Starts swapping to a file or device. |
| 168 | [`swapoff`](examples/swapoff.md) | `swapoff specialfile` | Stops swapping to a file or device. |
| 169 | [`reboot`](examples/reboot.md) | `reboot magic1, magic2, cmd, arg` | Reboots or powers off the system. |
| 170 | [`sethostname`](examples/sethostname.md) | `sethostname name, len` | Sets the host name. |
| 171 | [`setdomainname`](examples/setdomainname.md) | `setdomainname name, len` | Sets the NIS domain name. |
| 172 | [`iopl`](examples/iopl.md) | `iopl level` | Changes the I/O privilege level. |
| 173 | [`ioperm`](examples/ioperm.md) | `ioperm frm, num, onoff` | Sets I/O port permissions. |
| 175 | [`init_module`](examples/init_module.md) | `init_module umod, len, uargs` | Loads a kernel module from memory. |
| 176 | [`delete_module`](examples/delete_module.md) | `delete_module name_user, flags` | Unloads a kernel module. |
| 179 | [`quotactl`](examples/quotactl.md) | `quotactl cmd, special, id, addr` | Manipulates disk quotas. |
| 186 | [`gettid`](examples/gettid.md) | `gettid` | Gets the thread id. |
| 187 | [`readahead`](examples/readahead.md) | `readahead fd, offset, count` | Starts reading a file into the page cache. |
| 188 | [`setxattr`](examples/setxattr.md) | `setxattr path, name, value, size, flags` | Sets an extended attribute by path. |
| 189 | [`lsetxattr`](examples/lsetxattr.md) | `lsetxattr path, name, value, size, flags` | Sets an extended attribute without following a final symlink. |
| 190 | [`fsetxattr`](examples/fsetxattr.md) | `fsetxattr fd, name, value, size, flags` | Sets an extended attribute by descriptor. |
| 191 | [`getxattr`](examples/getxattr.md) | `getxattr path, name, value, size` | Gets an extended attribute by path. |
| 192 | [`lgetxattr`](examples/lgetxattr.md) | `lgetxattr path, name, value, size` | Gets an extended attribute without following a final symlink. |
| 193 | [`fgetxattr`](examples/fgetxattr.md) | `fgetxattr fd, name, value, size` | Gets an extended attribute by descriptor. |
| 194 | [`listxattr`](examples/listxattr.md) | `listxattr path, lst, size` | Lists extended attributes by path. |
| 195 | [`llistxattr`](examples/llistxattr.md) | `llistxattr path, lst, size` | Lists extended attributes without following a final symlink. |
| 196 | [`flistxattr`](examples/flistxattr.md) | `flistxattr fd, lst, size` | Lists extended attributes by descriptor. |
| 197 | [`removexattr`](examples/removexattr.md) | `removexattr path, name` | Removes an extended attribute by path. |
| 198 | [`lremovexattr`](examples/lremovexattr.md) | `lremovexattr path, name` | Removes an extended attribute without following a final symlink. |
| 199 | [`fremovexattr`](examples/fremovexattr.md) | `fremovexattr fd, name` | Removes an extended attribute by descriptor. |
| 200 | [`tkill`](examples/tkill.md) | `tkill tid, sig` | Sends a signal to a thread. |
| 201 | [`time`](examples/time.md) | `time tloc` | Gets the time in seconds. |
| 202 | [`futex`](examples/futex.md) | `futex uaddr, op, val, utime_arg, uaddr2, val3` | Fast user-space locking. |
| 203 | [`sched_setaffinity`](examples/sched_setaffinity.md) | `sched_setaffinity pid, len, user_mask_ptr` | Sets the CPU affinity mask of a process. |
| 204 | [`sched_getaffinity`](examples/sched_getaffinity.md) | `sched_getaffinity pid, len, user_mask_ptr` | Gets the CPU affinity mask of a process. |
| 206 | [`io_setup`](examples/io_setup.md) | `io_setup nr_reqs, ctx` | Creates an asynchronous I/O context. |
| 207 | [`io_destroy`](examples/io_destroy.md) | `io_destroy ctx` | Destroys an asynchronous I/O context. |
| 208 | [`io_getevents`](examples/io_getevents.md) | `io_getevents ctx_id, min_nr, nr, events, timeout` | Reads asynchronous I/O completion events. |
| 209 | [`io_submit`](examples/io_submit.md) | `io_submit ctx_id, nr, iocbpp` | Submits asynchronous I/O requests. |
| 210 | [`io_cancel`](examples/io_cancel.md) | `io_cancel ctx_id, iocb, result` | Cancels an asynchronous I/O request. |
| 213 | [`epoll_create`](examples/epoll_create.md) | `epoll_create size` | Creates an epoll instance. |
| 216 | [`remap_file_pages`](examples/remap_file_pages.md) | `remap_file_pages start, size, prot, pgoff, flags` | Creates a nonlinear file mapping (deprecated). |
| 217 | [`getdents64`](examples/getdents64.md) | `getdents64 fd, dirent, count` | Reads directory entries. |
| 218 | [`set_tid_address`](examples/set_tid_address.md) | `set_tid_address tidptr` | Sets the `clear_child_tid` address. |
| 219 | [`restart_syscall`](examples/restart_syscall.md) | `restart_syscall` | Restarts a syscall interrupted by a signal. |
| 220 | [`semtimedop`](examples/semtimedop.md) | `semtimedop semid, sops, nsops, timeout` | Performs semaphore operations with a timeout. |
| 221 | [`fadvise64`](examples/fadvise64.md) | `fadvise64 fd, offset, len, advice` | Gives advice about file access patterns. |
| 222 | [`timer_create`](examples/timer_create.md) | `timer_create which_clock, timer_event_spec, created_timer_id` | Creates a POSIX per-process timer. |
| 223 | [`timer_settime`](examples/timer_settime.md) | `timer_settime timer_id, flags, new_setting, old_setting` | Arms or disarms a POSIX timer. |
| 224 | [`timer_gettime`](examples/timer_gettime.md) | `timer_gettime timer_id, setting` | Gets the time left on a POSIX timer. |
| 225 | [`timer_getoverrun`](examples/timer_getoverrun.md) | `timer_getoverrun timer_id` | Gets the overrun count of a POSIX timer. |
| 226 | [`timer_delete`](examples/timer_delete.md) | `timer_delete timer_id` | Deletes a POSIX timer. |
| 227 | [`clock_settime`](examples/clock_settime.md) | `clock_settime which_clock, tp` | Sets a clock. |
| 228 | [`clock_gettime`](examples/clock_gettime.md) | `clock_gettime clk, tp` | Gets a clock value. |
| 229 | [`clock_getres`](examples/clock_getres.md) | `clock_getres clk, tp` | Gets a clock resolution. |
| 230 | [`clock_nanosleep`](examples/clock_nanosleep.md) | `clock_nanosleep clk, flags, rqtp, rmtp` | Sleeps on a given clock. |
| 231 | [`exit_group`](examples/exit_group.md) | `exit_group code` | Terminates every thread of the process. |
| 232 | [`epoll_wait`](examples/epoll_wait.md) | `epoll_wait epfd, events, maxevents, timeout` | Waits for epoll events. |
| 233 | [`epoll_ctl`](examples/epoll_ctl.md) | `epoll_ctl epfd, op, fd, event` | Controls an epoll instance. |
| 234 | [`tgkill`](examples/tgkill.md) | `tgkill tgid, tid, sig` | Sends a signal to a thread of a group. |
| 235 | [`utimes`](examples/utimes.md) | `utimes filename, utimes_arg` | Changes the access and modification times of a file. |
| 237 | [`mbind`](examples/mbind.md) | `mbind start, len, mode, nmask, maxnode, flags` | Sets the NUMA memory policy of a memory range. |
| 238 | [`set_mempolicy`](examples/set_mempolicy.md) | `set_mempolicy mode, nmask, maxnode` | Sets the default NUMA memory policy. |
| 239 | [`get_mempolicy`](examples/get_mempolicy.md) | `get_mempolicy policy, nmask, maxnode, addr, flags` | Gets the NUMA memory policy. |
| 240 | [`mq_open`](examples/mq_open.md) | `mq_open name, oflag, mode, attr` | Opens a POSIX message queue. |
| 241 | [`mq_unlink`](examples/mq_unlink.md) | `mq_unlink name` | Removes a POSIX message queue. |
| 242 | [`mq_timedsend`](examples/mq_timedsend.md) | `mq_timedsend mqdes, msg_ptr, msg_len, msg_prio, abs_timeout` | Sends a message to a POSIX message queue, with a timeout. |
| 243 | [`mq_timedreceive`](examples/mq_timedreceive.md) | `mq_timedreceive mqdes, msg_ptr, msg_len, msg_prio, abs_timeout` | Receives a message from a POSIX message queue, with a timeout. |
| 244 | [`mq_notify`](examples/mq_notify.md) | `mq_notify mqdes, notification` | Registers for notification on a POSIX message queue. |
| 245 | [`mq_getsetattr`](examples/mq_getsetattr.md) | `mq_getsetattr mqdes, mqstat, omqstat` | Gets or sets the attributes of a POSIX message queue. |
| 246 | [`kexec_load`](examples/kexec_load.md) | `kexec_load ent, nr_segments, segments, flags` | Loads a new kernel for later execution. |
| 247 | [`waitid`](examples/waitid.md) | `waitid which, pid, infop, options, ru` | Waits for a child process state change. |
| 248 | [`add_key`](examples/add_key.md) | `add_key typ, description, payload, plen, destringid` | Adds a key to the kernel keyring. |
| 249 | [`request_key`](examples/request_key.md) | `request_key typ, description, callout_info, destringid` | Requests a key from the kernel keyring. |
| 250 | [`keyctl`](examples/keyctl.md) | `keyctl cmd, arg2, arg3, arg4, arg5` | Manipulates the kernel keyring. |
| 251 | [`ioprio_set`](examples/ioprio_set.md) | `ioprio_set which, who, ioprio` | Sets the I/O scheduling class and priority. |
| 252 | [`ioprio_get`](examples/ioprio_get.md) | `ioprio_get which, who` | Gets the I/O scheduling class and priority. |
| 253 | [`inotify_init`](examples/inotify_init.md) | `inotify_init` | Creates an inotify instance. |
| 254 | [`inotify_add_watch`](examples/inotify_add_watch.md) | `inotify_add_watch fd, path, mask` | Adds a watch to an inotify instance. |
| 255 | [`inotify_rm_watch`](examples/inotify_rm_watch.md) | `inotify_rm_watch fd, wd` | Removes a watch from an inotify instance. |
| 256 | [`migrate_pages`](examples/migrate_pages.md) | `migrate_pages pid, maxnode, frm, dst` | Moves the pages of a process to other NUMA nodes. |
| 257 | [`openat`](examples/openat.md) | `openat dfd, file, flags, mode` | Opens a file relative to a directory. |
| 258 | [`mkdirat`](examples/mkdirat.md) | `mkdirat dfd, path, mode` | Creates a directory relative to a directory. |
| 259 | [`mknodat`](examples/mknodat.md) | `mknodat dfd, filename, mode, dev` | Creates a filesystem node relative to a directory. |
| 260 | [`fchownat`](examples/fchownat.md) | `fchownat dfd, filename, user, group, flag` | Changes ownership relative to a directory. |
| 261 | [`futimesat`](examples/futimesat.md) | `futimesat dfd, filename, utimes_arg` | Changes file times relative to a directory (obsolete). |
| 262 | [`newfstatat`](examples/newfstatat.md) | `newfstatat dfd, file, buf, flag` | Gets file status relative to a directory. |
| 263 | [`unlinkat`](examples/unlinkat.md) | `unlinkat dfd, path, flag` | Removes a name relative to a directory. |
| 264 | [`renameat`](examples/renameat.md) | `renameat olddfd, oldname, newdfd, newname` | Renames relative to directories. |
| 265 | [`linkat`](examples/linkat.md) | `linkat olddfd, oldname, newdfd, newname, flags` | Creates a hard link relative to directories. |
| 266 | [`symlinkat`](examples/symlinkat.md) | `symlinkat oldname, newdfd, newname` | Creates a symbolic link relative to a directory. |
| 267 | [`readlinkat`](examples/readlinkat.md) | `readlinkat dfd, path, buf, bufsiz` | Reads a symbolic link relative to a directory. |
| 268 | [`fchmodat`](examples/fchmodat.md) | `fchmodat dfd, file, mode` | Changes permissions relative to a directory. |
| 269 | [`faccessat`](examples/faccessat.md) | `faccessat dfd, file, mode` | Checks permissions relative to a directory. |
| 270 | [`pselect6`](examples/pselect6.md) | `pselect6 n, inp, outp, exp, tsp, sig` | `select` with a timespec and signal mask. |
| 271 | [`ppoll`](examples/ppoll.md) | `ppoll ufds, nfds, tsp, sigmask, sigsetsize` | `poll` with a timespec and signal mask. |
| 272 | [`unshare`](examples/unshare.md) | `unshare unshare_flags` | Disassociates parts of the process execution context. |
| 273 | [`set_robust_list`](examples/set_robust_list.md) | `set_robust_list head, len` | Sets the robust futex list of the thread. |
| 274 | [`get_robust_list`](examples/get_robust_list.md) | `get_robust_list pid, head_ptr, len_ptr` | Gets the robust futex list of a thread. |
| 275 | [`splice`](examples/splice.md) | `splice fd_in, off_in, fd_out, off_out, len, flags` | Moves data between a pipe and a descriptor. |
| 276 | [`tee`](examples/tee.md) | `tee fdin, fdout, len, flags` | Duplicates pipe content without consuming it. |
| 277 | [`sync_file_range`](examples/sync_file_range.md) | `sync_file_range fd, offset, nbytes, flags` | Syncs a range of a file. |
| 278 | [`vmsplice`](examples/vmsplice.md) | `vmsplice fd, iov, nr_segs, flags` | Maps user memory into a pipe. |
| 279 | [`move_pages`](examples/move_pages.md) | `move_pages pid, nr_pages, pages, nodes, status, flags` | Moves individual pages to other NUMA nodes. |
| 280 | [`utimensat`](examples/utimensat.md) | `utimensat dfd, filename, utimes_arg, flags` | Changes file times with nanosecond precision. |
| 281 | [`epoll_pwait`](examples/epoll_pwait.md) | `epoll_pwait epfd, events, maxevents, timeout, sigmask, sigsetsize` | `epoll_wait` with a signal mask. |
| 282 | [`signalfd`](examples/signalfd.md) | `signalfd ufd, user_mask, sizemask` | Creates a descriptor for signals. |
| 283 | [`timerfd_create`](examples/timerfd_create.md) | `timerfd_create clockid, flags` | Creates a timer descriptor. |
| 284 | [`eventfd`](examples/eventfd.md) | `eventfd count` | Creates an event descriptor. |
| 285 | [`fallocate`](examples/fallocate.md) | `fallocate fd, mode, offset, len` | Preallocates file space. |
| 286 | [`timerfd_settime`](examples/timerfd_settime.md) | `timerfd_settime ufd, flags, utmr, otmr` | Arms or disarms a timer descriptor. |
| 287 | [`timerfd_gettime`](examples/timerfd_gettime.md) | `timerfd_gettime ufd, otmr` | Gets the time left on a timer descriptor. |
| 288 | [`accept4`](examples/accept4.md) | `accept4 fd, addr, addrlen, flags` | Accepts a connection with flags. |
| 289 | [`signalfd4`](examples/signalfd4.md) | `signalfd4 ufd, user_mask, sizemask, flags` | Creates a descriptor for signals, with flags. |
| 290 | [`eventfd2`](examples/eventfd2.md) | `eventfd2 count, flags` | Creates an event descriptor with flags. |
| 291 | [`epoll_create1`](examples/epoll_create1.md) | `epoll_create1 flags` | Creates an epoll instance. |
| 292 | [`dup3`](examples/dup3.md) | `dup3 oldfd, newfd, flags` | Duplicates a descriptor with flags. |
| 293 | [`pipe2`](examples/pipe2.md) | `pipe2 fds, flags` | Creates a pipe with flags. |
| 294 | [`inotify_init1`](examples/inotify_init1.md) | `inotify_init1 flags` | Creates an inotify instance with flags. |
| 295 | [`preadv`](examples/preadv.md) | `preadv fd, vec, vlen, pos_l, pos_h` | Vectored read at an offset. |
| 296 | [`pwritev`](examples/pwritev.md) | `pwritev fd, vec, vlen, pos_l, pos_h` | Vectored write at an offset. |
| 297 | [`rt_tgsigqueueinfo`](examples/rt_tgsigqueueinfo.md) | `rt_tgsigqueueinfo tgid, pid, sig, uinfo` | Queues a signal with data to a thread of a group. |
| 298 | [`perf_event_open`](examples/perf_event_open.md) | `perf_event_open attr_uptr, pid, cpu, group_fd, flags` | Opens a performance monitoring event. |
| 299 | [`recvmmsg`](examples/recvmmsg.md) | `recvmmsg fd, msg, vlen, flags, timeout` | Receives several messages from a socket. |
| 300 | [`fanotify_init`](examples/fanotify_init.md) | `fanotify_init flags, event_f_flags` | Creates a fanotify group. |
| 301 | [`fanotify_mark`](examples/fanotify_mark.md) | `fanotify_mark fanotify_fd, flags, mask_1, mask_2, dfd, pathname` | Adds, removes or modifies a fanotify mark. |
| 302 | [`prlimit64`](examples/prlimit64.md) | `prlimit64 pid, resource, new_rlim, old_rlim` | Gets or sets a resource limit of a process. |
| 303 | [`name_to_handle_at`](examples/name_to_handle_at.md) | `name_to_handle_at dfd, name, handle, mnt_id, flag` | Gets a file handle for a path. |
| 304 | [`open_by_handle_at`](examples/open_by_handle_at.md) | `open_by_handle_at mountdirfd, handle, flags` | Opens a file from a file handle. |
| 305 | [`clock_adjtime`](examples/clock_adjtime.md) | `clock_adjtime which_clock, tx` | Tunes a clock. |
| 306 | [`syncfs`](examples/syncfs.md) | `syncfs fd` | Flushes the filesystem of a descriptor. |
| 307 | [`sendmmsg`](examples/sendmmsg.md) | `sendmmsg fd, msg, vlen, flags` | Sends several messages on a socket. |
| 308 | [`sys_setns`](examples/sys_setns.md) | `sys_setns fd, nstype` | Moves the thread into a namespace. |
| 309 | [`getcpu`](examples/getcpu.md) | `getcpu cpu, node, cache` | Gets the CPU and NUMA node of the caller. |
| 310 | [`process_vm_readv`](examples/process_vm_readv.md) | `process_vm_readv pid, lvec, liovcnt, rvec, riovcnt, flags` | Reads memory of another process. |
| 311 | [`process_vm_writev`](examples/process_vm_writev.md) | `process_vm_writev pid, lvec, liovcnt, rvec, riovcnt, flags` | Writes memory of another process. |
| 312 | [`kcmp`](examples/kcmp.md) | `kcmp pid1, pid2, typ, idx1, idx2` | Compares two processes for shared kernel resources. |
| 313 | [`finit_module`](examples/finit_module.md) | `finit_module fd, uargs, flags` | Loads a kernel module from a file descriptor. |
| 314 | [`sched_setattr`](examples/sched_setattr.md) | `sched_setattr pid, attr, flags` | Sets scheduling policy and attributes. |
| 315 | [`sched_getattr`](examples/sched_getattr.md) | `sched_getattr pid, attr, size, flags` | Gets scheduling policy and attributes. |
| 316 | [`renameat2`](examples/renameat2.md) | `renameat2 olddfd, oldname, newdfd, newname, flags` | Renames with flags. |
| 317 | [`seccomp`](examples/seccomp.md) | `seccomp op, flags, uargs` | Operates on the secure computing state. |
| 318 | [`getrandom`](examples/getrandom.md) | `getrandom buf, count, flags` | Gets random bytes. |
| 319 | [`memfd_create`](examples/memfd_create.md) | `memfd_create name, flags` | Creates an anonymous file. |
| 320 | [`kexec_file_load`](examples/kexec_file_load.md) | `kexec_file_load kernel_fd, initrd_fd, cmdline_len, cmdline_ptr, flags` | Loads a new kernel from files for later execution. |
| 321 | [`bpf`](examples/bpf.md) | `bpf cmd, attr, size, attr_common, size_common` | Performs a BPF operation. |
| 322 | [`execveat`](examples/execveat.md) | `execveat dfd, file, argv, envp, flags` | Executes a program relative to a directory. |
| 323 | [`userfaultfd`](examples/userfaultfd.md) | `userfaultfd flags` | Creates a descriptor for user-space page-fault handling. |
| 324 | [`membarrier`](examples/membarrier.md) | `membarrier cmd, flags, cpu_id` | Issues memory barriers on a set of threads. |
| 325 | [`mlock2`](examples/mlock2.md) | `mlock2 start, len, flags` | Locks pages in memory, with flags. |
| 326 | [`copy_file_range`](examples/copy_file_range.md) | `copy_file_range fd_in, off_in, fd_out, off_out, len, flags` | Copies data between files inside the kernel. |
| 327 | [`preadv2`](examples/preadv2.md) | `preadv2 fd, vec, vlen, pos_l, pos_h, flags` | Vectored read at an offset, with flags. |
| 328 | [`pwritev2`](examples/pwritev2.md) | `pwritev2 fd, vec, vlen, pos_l, pos_h, flags` | Vectored write at an offset, with flags. |
| 329 | [`pkey_mprotect`](examples/pkey_mprotect.md) | `pkey_mprotect start, len, prot, pkey` | Changes memory protection with a protection key. |
| 330 | [`pkey_alloc`](examples/pkey_alloc.md) | `pkey_alloc flags, init_val` | Allocates a protection key. |
| 331 | [`pkey_free`](examples/pkey_free.md) | `pkey_free pkey` | Frees a protection key. |
| 332 | [`statx`](examples/statx.md) | `statx dfd, file, flags, mask, buffer` | Gets extended file status. |
| 333 | [`io_pgetevents`](examples/io_pgetevents.md) | `io_pgetevents ctx_id, min_nr, nr, events, timeout, sig` | Reads asynchronous I/O events with a signal mask. |
| 334 | [`rseq`](examples/rseq.md) | `rseq rs, rseq_len, flags, sig` | Registers a restartable sequence area. |
| 335 | [`uretprobe`](examples/uretprobe.md) | `uretprobe` | Returns from a uprobe return trampoline. |
| 336 | [`uprobe`](examples/uprobe.md) | `uprobe` | Enters a uprobe trampoline. |
| 424 | [`pidfd_send_signal`](examples/pidfd_send_signal.md) | `pidfd_send_signal pidfd, sig, info, flags` | Sends a signal through a pidfd. |
| 425 | [`io_uring_setup`](examples/io_uring_setup.md) | `io_uring_setup entries, params` | Creates an io_uring instance. |
| 426 | [`io_uring_enter`](examples/io_uring_enter.md) | `io_uring_enter fd, to_submit, min_complete, flags, sig, sigsz` | Submits and waits for io_uring work. |
| 427 | [`io_uring_register`](examples/io_uring_register.md) | `io_uring_register fd, opcode, arg, nr_args` | Registers resources with io_uring. |
| 428 | [`open_tree`](examples/open_tree.md) | `open_tree dfd, path, flags` | Opens a mount tree as a descriptor. |
| 429 | [`move_mount`](examples/move_mount.md) | `move_mount from_dfd, from_path, to_dfd, to_path, ms_flags` | Moves a mount. |
| 430 | [`fsopen`](examples/fsopen.md) | `fsopen fs_name, flags` | Opens a filesystem context. |
| 431 | [`fsconfig`](examples/fsconfig.md) | `fsconfig fs_fd, cmd, key, value, aux` | Configures a filesystem context. |
| 432 | [`fsmount`](examples/fsmount.md) | `fsmount fs_fd, flags, ms_flags` | Creates a mount from a filesystem context. |
| 433 | [`fspick`](examples/fspick.md) | `fspick dfd, path, flags` | Opens a filesystem context for an existing mount. |
| 434 | [`pidfd_open`](examples/pidfd_open.md) | `pidfd_open pid, flags` | Gets a descriptor for a process. |
| 435 | [`clone3`](examples/clone3.md) | `clone3 uargs, size` | Creates a child with extended arguments. |
| 436 | [`close_range`](examples/close_range.md) | `close_range fd, max_fd, flags` | Closes a range of descriptors. |
| 437 | [`openat2`](examples/openat2.md) | `openat2 dfd, filename, how, size` | Opens a file with extended resolution options. |
| 438 | [`pidfd_getfd`](examples/pidfd_getfd.md) | `pidfd_getfd pidfd, fd, flags` | Duplicates a descriptor of another process. |
| 439 | [`faccessat2`](examples/faccessat2.md) | `faccessat2 dfd, file, mode, flags` | Checks permissions with flags. |
| 440 | [`process_madvise`](examples/process_madvise.md) | `process_madvise pidfd, vec, vlen, behavior, flags` | Gives memory advice for another process. |
| 441 | [`epoll_pwait2`](examples/epoll_pwait2.md) | `epoll_pwait2 epfd, events, maxevents, timeout, sigmask, sigsetsize` | Waits for epoll events with a nanosecond timeout and signal mask. |
| 442 | [`mount_setattr`](examples/mount_setattr.md) | `mount_setattr dfd, path, flags, uattr, usize` | Changes the properties of a mount. |
| 443 | [`quotactl_fd`](examples/quotactl_fd.md) | `quotactl_fd fd, cmd, id, addr` | Manipulates disk quotas by descriptor. |
| 444 | [`landlock_create_ruleset`](examples/landlock_create_ruleset.md) | `landlock_create_ruleset attr, size, flags` | Creates a Landlock ruleset. |
| 445 | [`landlock_add_rule`](examples/landlock_add_rule.md) | `landlock_add_rule ruleset_fd, rule_type, rule_attr, flags` | Adds a rule to a Landlock ruleset. |
| 446 | [`landlock_restrict_self`](examples/landlock_restrict_self.md) | `landlock_restrict_self ruleset_fd, flags` | Enforces a Landlock ruleset on the thread. |
| 447 | [`memfd_secret`](examples/memfd_secret.md) | `memfd_secret flags` | Creates a memory area hidden from the kernel. |
| 448 | [`process_mrelease`](examples/process_mrelease.md) | `process_mrelease pidfd, flags` | Releases the memory of a dying process. |
| 449 | [`futex_waitv`](examples/futex_waitv.md) | `futex_waitv waiters, nr_futexes, flags, timeout, clockid` | Waits on several futexes. |
| 450 | [`set_mempolicy_home_node`](examples/set_mempolicy_home_node.md) | `set_mempolicy_home_node start, len, home_node, flags` | Sets the home NUMA node of a memory policy. |
| 451 | [`cachestat`](examples/cachestat.md) | `cachestat fd, cstat_range, cstat, flags` | Gets page cache statistics of a file range. |
| 452 | [`fchmodat2`](examples/fchmodat2.md) | `fchmodat2 dfd, filename, mode, flags` | Changes permissions relative to a directory, with flags. |
| 453 | [`map_shadow_stack`](examples/map_shadow_stack.md) | `map_shadow_stack addr, size, flags` | Maps a shadow stack. |
| 454 | [`futex_wake`](examples/futex_wake.md) | `futex_wake uaddr, mask, nr, flags` | Wakes waiters on a futex. |
| 455 | [`futex_wait`](examples/futex_wait.md) | `futex_wait uaddr, val, mask, flags, timespec, clockid` | Waits on a futex. |
| 456 | [`futex_requeue`](examples/futex_requeue.md) | `futex_requeue waiters, flags, nr_wake, nr_requeue` | Wakes and requeues waiters between futexes. |
| 457 | [`statmount`](examples/statmount.md) | `statmount req, buf, bufsize, flags` | Gets information about a mount. |
| 458 | [`listmount`](examples/listmount.md) | `listmount req, mnt_ids, nr_mnt_ids, flags` | Lists mounts. |
| 459 | [`lsm_get_self_attr`](examples/lsm_get_self_attr.md) | `lsm_get_self_attr attr, ctx, size, flags` | Gets a Linux Security Module attribute of the caller. |
| 460 | [`lsm_set_self_attr`](examples/lsm_set_self_attr.md) | `lsm_set_self_attr attr, ctx, size, flags` | Sets a Linux Security Module attribute of the caller. |
| 461 | [`lsm_list_modules`](examples/lsm_list_modules.md) | `lsm_list_modules ids, size, flags` | Lists active Linux Security Modules. |
| 462 | [`mseal`](examples/mseal.md) | `mseal start, len, flags` | Seals a memory range against changes. |
| 463 | [`setxattrat`](examples/setxattrat.md) | `setxattrat dfd, path, at_flags, name, args, size` | Sets an extended attribute relative to a directory. |
| 464 | [`getxattrat`](examples/getxattrat.md) | `getxattrat dfd, path, at_flags, name, args, size` | Gets an extended attribute relative to a directory. |
| 465 | [`listxattrat`](examples/listxattrat.md) | `listxattrat dfd, path, at_flags, lst, size` | Lists extended attributes relative to a directory. |
| 466 | [`removexattrat`](examples/removexattrat.md) | `removexattrat dfd, path, at_flags, name` | Removes an extended attribute relative to a directory. |
| 467 | [`open_tree_attr`](examples/open_tree_attr.md) | `open_tree_attr dfd, path, flags, uattr, usize` | Opens a mount tree and changes its attributes. |
| 468 | [`file_getattr`](examples/file_getattr.md) | `file_getattr dfd, filename, attr, usize, at_flags` | Gets the filesystem attributes of a file. |
| 469 | [`file_setattr`](examples/file_setattr.md) | `file_setattr dfd, filename, attr, usize, at_flags` | Sets the filesystem attributes of a file. |
| 470 | [`listns`](examples/listns.md) | `listns req, ns_ids, nr_ns_ids, flags` | Lists namespaces. |
| 471 | [`rseq_slice_yield`](examples/rseq_slice_yield.md) | `rseq_slice_yield` | Yields the CPU when the restartable-sequence time slice is extended. |
| 472 | [`fchroot`](examples/fchroot.md) | `fchroot fd, flags` | Changes the root directory by descriptor. |

## Not implemented by the kernel

These numbers return `-ENOSYS` in Linux 7.3, so FLIB has no macro for them: 134 uselib, 156 _sysctl, 174 create_module, 177 get_kernel_syms, 178 query_module, 180 nfsservctl, 181 getpmsg, 182 putpmsg, 183 afs_syscall, 184 tuxcall, 185 security, 205 set_thread_area, 211 get_thread_area, 212 lookup_dcookie, 214 epoll_ctl_old, 215 epoll_wait_old, 236 vserver.

The x32 ABI (512 to 547) is not covered, and numbers 337 to 423 do not exist on x86-64.
