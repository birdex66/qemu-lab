# Lab change notes

## 2026-12-17 — current status

Source: setup report and terminal output supplied by the user.

- **Hardware/setup (reported):** OptiPlex 5040 host; QEMU/KVM; Debian 13 guest with 2 virtual CPUs and 2 GiB RAM; virtio block and network devices; cloud-init seed device; QEMU GDB stub.
- **Achievements (reported):** Guest boots and accepts login; GEF connects to the guest kernel with symbols; project is available in the container over SSH through a jump host.
- **Achievements (verified from shared output):** `__x64_sys_openat` hardware breakpoint hit once; an SSH command to the container exited 0.
- **Plan (reported):** Exercise an eBPF program in the guest next session.
- **Unresolved:** See [ISSUES.md](../ISSUES.md).
