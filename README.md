# Sandbox learning

My notes and small programs from learning Linux process management, Rust, and namespaces. I used C for the process examples, then built a command executor in Rust to put some of that learning together.

## Linux processes

The examples are in [`01-process-management`](01-process-management/).

I started with PID and PPID to understand how a process relates to its parent. The programs sleep for a while so there is time to look at them from another terminal.

With `fork()`, both the parent and child continue from the same point in the code. The return value tells them apart: `0` in the child and the child's PID in the parent. There is no guarantee which one runs first.

`exec()` replaces the program running inside a process and keeps its PID. In my example, `execlp()` replaces the program with `ls -l`. If that works, the code after it never runs. That made the usual fork-and-exec pattern easier to follow: create a child, then have it run the command.

I used `waitpid()` for the parent to collect the child's exit status. The zombie example shows why this matters. The child has already exited, but its termination information stays around while the parent sleeps. Once the parent calls `waitpid()`, the child is reaped.

For signals, I added a `SIGTERM` handler that sets a flag so the main loop can finish and print its cleanup message. `SIGKILL` cannot be handled, so the program gets no chance to do that cleanup.

## Rust basics

In [`02-rust-fundamentals`](02-rust-fundamentals/), I worked with ownership, borrowing, structs, enums, and `Result`.

The string example helped with ownership. Passing `&s1` lets a function read the string, and `&mut s1` lets it modify the string without taking ownership. But `let s2 = s1` moves ownership, so I cannot keep using `s1` afterwards.

I used a struct to group a command with its arguments and an enum to represent success or failure with a code. For error handling, parsing `"abc"` as a number gives an error that I handle through `match`. It was a small way to practise dealing with both outcomes of a `Result`.

## Command executor

[`03-command-executor`](03-command-executor/) takes a command and its arguments, runs it using `std::process::Command`, and prints stdout, stderr, and the exit status.

One detail that mattered here: getting `Ok` from `.output()` does not mean the command succeeded. It means the command ran and its output was collected. A command like `false` still gives `Ok`, with a failing exit status. A missing executable gives `Err` because it could not be started.

The executor passes back the child's exit code when available, otherwise it uses `1`. It collects output before printing it, and passes arguments directly to the program, so it does not interpret shell pipes or redirection.

## Linux namespaces

Namespaces let processes have different views of resources while sharing the same kernel. I focused on user IDs, visible processes, and networking.

[`04-linux-namespaces/01_unshare.sh`](04-linux-namespaces/01_unshare.sh) prints the current identity, namespace IDs, and network interfaces, then uses `unshare` to try the same checks inside new namespaces.

The user namespace maps my outside UID to root inside. That mapping does not give me root access on the host. With the PID namespace and `--fork`, the new shell should become PID `1`; `--mount-proc` makes `ps` use that namespace's process view. The network namespace should start with just loopback and no configured connection to the outside network.

I could check the script's syntax and the outside inspection here, but `unshare` failed when writing `/proc/self/uid_map` with `Operation not permitted`. So the inside results still need checking on a host that allows the mapping.

The filesystem is still shared in this experiment. Separating process visibility and networking does not automatically restrict file access. The command executor also still runs with the context it inherits; adding this experiment does not turn it into a sandbox.

## References

- [The Linux Programmer's Guide](https://www.linuxdoc.org/LDP/lpg/)
- [Sandboxes: A Primer on Containing Things That Don't Want to Be Contained](https://www.endorlabs.com/learn/sandboxes-a-primer-on-containing-things-that-dont-want-to-be-contained)
- [Fundamentals of Rust](https://jeffbailey.us/blog/2026/03/18/fundamentals-of-rust/)
