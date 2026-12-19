# Bpftrace lab update — 2026-12-19

## Summary
- (verified) Debian package listings show BCC tools, library and Python bindings at 0.31.0+ds-7, and bpftrace at 0.23.2-1.
- (verified) The VM launcher specifies 2 vCPUs, host CPU passthrough and 4 GiB RAM. The earlier setup report specified 2 GiB.
- (reported) Memory was raised to accommodate additional SSH and editor sessions.

## Changes
- (verified) Updated the overview, changelog, snapshot and issue list.
- (reported) The process tracing probe used `tracepoint:syscalls:sys_enter_execve` to print PID, command and filename. The literal version showed an empty child filename. The stack copy version showed the identity utility.
- (verified) The saved source contains the stack array and disassembly showing the copy, plus a saved trace. The literal version was not present in the inspected source.

## Reason
- (reported) The memory increase accommodates additional sessions. The cause of the trace discrepancy is unknown.
- (reported) The proposed explanation is that the probe cannot fault in a user page not yet mapped in the child. The planned control reads the literal first and repeats the trace.
- (reported) A syscall entry probe may miss a filename or argument. Whether a later hook such as `sched_process_exec` provides the needed completeness remains unconfirmed.

## Commands used
- (verified) Read the package listing, temporary mount information and saved source over SSH. Read the VM launcher configuration. No guest programs were run.

## Verification
- (verified) The temporary filesystem is tmpfs. Files stored there are lost on reboot.
- (verified) Package versions describe installed packages. No BCC lab results were provided or reviewed.
- (unknown) The saved trace was not reproduced. Launcher settings describe configuration and running guest resources remain unverified.

## Open issues
- See [ISSUES.md](../ISSUES.md).
