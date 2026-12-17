# Open issues and risks

## Open issues

- **Cloud-init:** Whether the seed device applies the intended guest configuration is unknown.
- **GEF remote I/O error:** GEF displayed `Remote I/O error: Function not implemented`; cause is unconfirmed.
- **eBPF activity:** No evidence yet that an eBPF program has been loaded or run in the guest. Planned for the next lab session.
- **Container persistence:** The user reports only the application configuration directory is persisted. SSH and Git configuration may be lost on container recreation; the container contents were not inspected.

## Risks

- The project is writable from the container; review changes before running them on the host.
- The container reportedly has outbound network access and shares the host kernel.
- `nokaslr`, if enabled, weakens guest kernel protection; limit it to lab use.
