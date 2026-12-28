# Open issues and risks

## System issues

- **Cloud-init:** Whether the seed device applies the intended guest configuration is unknown.
- **GEF remote I/O error:** GEF displayed `Remote I/O error: Function not implemented`; cause is unconfirmed.
## Lab issues

- **Trace discrepancy:** The reported literal version produced an empty child filename. The cause is unconfirmed. A user page not yet mapped after `fork` is a hypothesis. The planned control reads the literal before execution.
- **Trace completeness:** A syscall entry probe may miss a filename or argument. The suggestion to use `sched_process_exec` for more complete coverage remains unconfirmed.
- **Trace annotation:** The saved error trace labels -14 as SIGALRM. The reproduced syscall error is EFAULT.
- **Literal comparison:** The null pointer example does not test the earlier string literal hypothesis.

## System risks

- **Temporary lab storage:** The guest temporary filesystem is tmpfs. Lab files there will be lost on reboot unless saved elsewhere.
- **Container persistence:** The user reports only the application configuration directory is persisted. SSH and Git configuration may be lost on container recreation; the container contents were not inspected.

## Lab issues

- The setuid entry filter can miss shells without a matching entry. Read buffers may contain sensitive input. The script retains watch state without expiry.

## Risks

- The project is writable from the container; review changes before running them on the host.
- The container reportedly has outbound network access and shares the host kernel.
- `nokaslr`, if enabled, weakens guest kernel protection; limit it to lab use.
