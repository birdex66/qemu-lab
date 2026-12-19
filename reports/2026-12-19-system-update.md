# System update — 2026-12-19

## Summary
- (verified) Debian lists BCC tools, library and Python bindings at 0.31.0+ds-7 and bpftrace at 0.23.2-1.
- (verified) The VM launcher specifies 2 vCPUs, host CPU passthrough and 4 GiB RAM. The earlier setup report specified 2 GiB.

## Changes
- (reported) Memory was raised to accommodate additional SSH and editor sessions.
- (verified) The guest temporary filesystem and lab directory are on tmpfs.

## Reason
- (reported) Additional sessions motivated the memory increase.

## Commands used
- (verified) Read package listings, mount information and launcher configuration. No guest programs were run.

## Verification
- (verified) Package versions describe installed packages. The launcher describes configured resources.
- (unknown) Running guest resources were not independently checked. No BCC lab results were provided.

## Open issues
- See [ISSUES.md](../ISSUES.md) for the temporary storage risk.
