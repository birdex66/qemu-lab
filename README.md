# eBPF learning lab

A QEMU based Debian guest provides an environment for kernel debugging and planned eBPF experiments. Host and guest specifications below are from the user-provided setup report; achievements from terminal output are labeled separately.

## Hardware and capabilities

- **Host model:** OptiPlex 5040. (reported)
- **Virtualization:** QEMU with KVM acceleration. (reported)
- **Guest:** Debian 13 (reported). The current launcher configures 2 vCPUs, host CPU passthrough and 4 GiB RAM (verified in launcher; running guest unverified).
- **Virtual devices:** Virtio block storage for the guest disk and cloud-init seed, plus a virtio network device using user-mode networking and SSH forwarding. A QEMU GDB stub is enabled. (reported)
- **Debugging:** GEF connects to the QEMU GDB stub with guest kernel symbols. (reported)
- **Access:** SSH from a client through a jump host to a container with the project mounted. (reported)

## System achievements

- Debian guest boots and accepts a login; GEF connects to the kernel with symbols. (reported)
- A hardware breakpoint on `__x64_sys_openat` was hit once. (verified from shared output)
- The container provides access to the project. (reported)
- An SSH command to the container completed with exit status 0. (verified from shared output)
- BCC 0.31.0 and bpftrace 0.23.2 packages are installed. (verified in package listing)

## Lab 02: Monitoring shell activity

The reported demonstration linked a setuid entry to subsequent shell reads. The syscall trace showed a successful UID call and shell execution. Broader detection coverage remains open.

- [Lab report](reports/2026-12-21-lab-02-setuid-tracing.md)
- [Reviewed source](labs/lab-02-setuid-tracing/)

## Plans

- Compare monitoring coverage with and without a setuid entry.
## Lab 01: Exec tracing

The unprivileged reproduction confirmed that a null `execve` filename returns `EFAULT` and a valid stack copy executes successfully.

- [Lab report](reports/2026-12-21-lab-01-exec-tracing.md)
- [Source and probes](labs/lab-01-exec-tracing/)

## Plans

- Compare a valid string literal with a stack copy under the same trace.

## Records

- [Open issues and risks](ISSUES.md)
- [Change history](CHANGELOG.md)
- [Latest setup snapshot](snapshots/2026-12-19-setup.md)
- [System update](reports/2026-12-19-system-update.md)
- [Reports](reports/)
