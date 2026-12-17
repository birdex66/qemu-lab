# Hardware details update — 2026-12-17

## Summary
- (reported) The host model is OptiPlex 5040; the guest is Debian 13 with 2 virtual CPUs, 2 GiB RAM, virtio storage and networking, and QEMU/KVM acceleration.
- (verified) The GitHub-facing overview reports only the hardware and guest details authorized by the user; hostnames, usernames, IP addresses, keys, and machine paths are omitted.

## Changes
- (verified) Added guest device details to the README, setup snapshot, and inbox notes.
- (verified) Kept unresolved configuration questions in `ISSUES.md`.

## Reason
- (reported) The user authorized reporting host model and guest OS, CPU, memory, and devices while excluding identifying and connection details.

## Commands used
- (verified) Read and updated lab documentation. No host hardware probes or guest/container commands were run.

## Verification
- (verified) Documentation distinguishes user-reported specifications from outcomes visible in shared terminal output.

## Open issues
- See [ISSUES.md](../ISSUES.md).
