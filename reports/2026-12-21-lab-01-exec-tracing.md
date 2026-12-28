# Lab 01: Exec tracing

## Summary

A null filename pointer and a valid filename produce different `execve` results. A fresh unprivileged reproduction confirmed the saved result.

## Changes

- (verified) Copied the two C examples and entry/exit bpftrace script into [Lab 01](../labs/lab-01-exec-tracing/). The C copies retain the main functions and use standard includes. Original comments remain in the guest.

## Reason

The examples help distinguish a failed syscall from a successful process image replacement. They do not test the earlier hypothesis about a string literal's page mapping.

## Commands used

- (verified) Read the guest sources over SSH. No original files were changed.
- (verified) A directory creation attempt inside the lab folder failed with permission denied. A fresh directory was then created in the guest temporary area.
- (verified) With the new directory as `workdir`, the reproduction used the following commands. `source` denotes each reviewed C file. Local paths are omitted.

```sh
workdir=$(mktemp -d /tmp/ebpf-review-XXXXXX)
export TMPDIR="$workdir"
gcc "$source" -o "$workdir/error"
gcc "$source" -o "$workdir/correct"
strace -f -e trace=execve -o "$workdir/error.trace" "$workdir/error"
strace -f -e trace=execve -o "$workdir/correct.trace" "$workdir/correct"
```

## Verification

- (verified) The error child returned `-1 EFAULT` from `execve(NULL, NULL, NULL)`.
- (verified) The other child executed `whoami` and `execve` returned 0 in the trace. Both examples created a child with `fork`.
- (verified) The saved annotation calls syscall return -14 SIGALRM. The reproduced error is EFAULT, consistent with Linux errno 14.

## What this teaches

`execve` needs a readable filename pointer. A null pointer causes the kernel to reject the call. On success the process image is replaced, and the tracer can show the successful syscall result. The PID remains associated with the process across exec. `strace -f` followed the child, which is essential to see its call.

## Experiments to try next

- Compare a valid literal with a stack copy using the same trace. Hypothesis: both are valid arguments to `execve`. Check the syscall results before attributing any bpftrace difference to page mapping.

## Open issues

- See [ISSUES.md](../ISSUES.md). Temporary reproduction files remain in the new guest directory and may disappear on reboot.
