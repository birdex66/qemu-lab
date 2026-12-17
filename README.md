# eBPF learning lab

A QEMU based Debian guest provides an environment for kernel debugging and planned eBPF experiments. Host and guest specifications below are from the user-provided setup report; achievements from terminal output are labeled separately.

## Hardware and capabilities

- **Host model:** OptiPlex 5040. (reported)
- **Virtualization:** QEMU with KVM acceleration. (reported)
- **Guest:** Debian 13, configured with 2 virtual CPUs and 2 GiB RAM. (reported)
- **Virtual devices:** Virtio block storage for the guest disk and cloud-init seed, plus a virtio network device using user-mode networking and SSH forwarding. A QEMU GDB stub is enabled. (reported)
- **Debugging:** GEF connects to the QEMU GDB stub with guest kernel symbols. (reported)
- **Access:** SSH from a client through a jump host to a container with the project mounted. (reported)

## Achievements

- Debian guest boots and accepts a login; GEF connects to the kernel with symbols. (reported)
- A hardware breakpoint on `__x64_sys_openat` was hit once. (verified from shared output)
- The container provides access to the project. (reported)
- An SSH command to the container completed with exit status 0. (verified from shared output)

## Plans

- Exercise an eBPF program in the guest during the next lab session.

## Records

- [Open issues and risks](ISSUES.md)
- [Change history](CHANGELOG.md)
- [Setup snapshot](snapshots/2026-12-16-setup.md)
- [Reports](reports/)
