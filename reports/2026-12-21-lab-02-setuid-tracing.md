# Lab 02: Monitoring shell activity with bpftrace

## Summary

The reported demonstration produced a root shell. The trace linked a setuid entry to subsequent shell reads.

## Objective

Observe activity following a privilege change and assess whether the trace provides a useful alert for the demonstration. The stack overflow supplies the scenario for the monitoring exercise.

## Scenario

- (reported) The challenge asks for a random number and reads input into a buffer without an adequate bound.
- (reported) The demonstration uses a stack overflow. The shellcode attempts `setuid(0)` and executes a shell with `execve`.

## Method

- (verified) The current bpftrace script marks a PID at `sys_enter_setuid` and inspects buffers returned by subsequent reads for that PID.
- (reported) The challenge and trace were run together, followed by `whoami` and an echo command in the shell.

## Observations

| Evidence | Result |
| --- | --- |
| Challenge output | (reported) Read 104 bytes and printed an incorrect guess before the shell appeared. |
| Shell output | (reported) `whoami` returned `root`; `echo "hi"` printed `hi`. |
| Trace | (reported) A setuid entry was followed by reads containing an ELF header, `whoami` and `echo "hi"`. |

## Syscall trace

The user supplied a separate `strace` session. The first attach targeted a nonexistent process. The next attach showed the following relevant events, with addresses and local paths omitted.

```text
read(0, ..., 512) = 104
setuid(0) = 0
execve("/bin/sh", NULL, NULL) = 0
getuid() = 0
geteuid() = 0
read(0, "whoami\n", 8192) = 7
vfork() = ...
wait4(...) = ...
```

- (reported) This trace shows a successful setuid call and shell execution in the traced process.
- (reported) The shell read `whoami`, created a child and waited for it. The trace also shows ordinary shell startup and library loading.
- (unknown) The input buffer's capacity is not established by the `read` count alone. The user described the challenge as vulnerable to a stack overflow.

## Reason

The demonstration provides a controlled way to compare a narrow bpftrace signal with syscall results. The shared trace shows the call succeeded and the process then had UID 0. Its previous UID is not shown.

## What this teaches

A read can write past a buffer when the requested length exceeds its capacity. The reported trace shows the subsequent UID call and shell image replacement. The bpftrace script correlates a PID with read buffers, which can expose input without establishing command execution.

## Interpretation

The shared shell output supports the reported privilege outcome. The bpftrace output links a setuid entry to later reads under the watched PID. The separate syscall trace provides evidence of successful calls. It does not show the UID before the call. It provides a useful signal for this demonstration, while a setuid entry alone cannot establish that privileges changed. Read data shows input received by the process and does not prove each command executed.

## Limitations and next steps

- The script watches PIDs after setuid entry and does not expire its watch state. Activity from a shell without a matching entry can be missed. An unprivileged process can also attempt setuid.
- Read buffers may contain sensitive input. The trace can collect binary data and shell builtins as well as external command input.
- (reported) Broader monitoring is needed to detect other attacks. Candidate follow-up work includes observing execution and privilege-change outcomes and testing coverage against shells without a setuid entry.
- (reported) The reported results are supported by the supplied traces and source code. The privilege escalation demonstration was not rerun during this review.

## Experiments to try next

- Compare a harmless shell session with and without a setuid call. Hypothesis: the current filter misses the latter. Check whether the trace reports the same input in both cases.
- Compare syscall entry with the return value in a benign UID test. Hypothesis: entry alone cannot distinguish success from failure. Check the exit results.

## Changes

- (verified) Recorded reviewed source and the supplied observations. The exploit companion was inspected for scope and remains in the guest because it contains a local account path and launches a privilege escalation demonstration.

## Commands used

- (verified) Read the guest trace script over SSH and reviewed the supplied `strace` output. No guest programs were run by the recorder.
- (reported) The user ran the challenge and bpftrace and supplied the output summarized above.

## Verification

- (verified) The source and script were read. The supplied trace was reviewed without running the challenge.

## Open issues

- See [ISSUES.md](../ISSUES.md).
