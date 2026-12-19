# Bpftrace process tracing lab — 2026-12-19

## Summary
- (reported) The exercise traced `execve` after `fork` using the syscall entry tracepoint.

## Changes
- (reported) The probe printed PID, command and filename. The literal version showed an empty child filename. The stack copy version showed `whoami`.
- (verified) The saved source and disassembly show the stack copy and include a saved trace. The literal version was absent from the inspected source.

## Reason
- (unknown) The cause of the difference is unconfirmed. A page not yet mapped in the child is a hypothesis.
- (reported) A syscall entry probe may miss a filename or argument. The completeness of a later hook such as `sched_process_exec` remains unconfirmed.

## Lab code

- [Saved C source](../labs/exec-tracing/exec_whoami.c) contains the stack copy version, saved disassembly and trace output.
- [Probe script](../labs/exec-tracing/execve.bt) reconstructs the reported bpftrace command.

## Commands used
- (verified) Read the saved source over SSH. No guest programs were run by the recorder.

## Verification
- (verified) The saved source contains the stack copy, disassembly and trace.
- (unknown) The trace was not reproduced. The planned control reads the literal before execution and repeats the trace.

## Open issues
- See [ISSUES.md](../ISSUES.md).
