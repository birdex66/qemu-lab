# Lab change notes

## 2026-12-17 — current status

Source: setup report and terminal output supplied by the user.

- **Hardware/setup (reported):** OptiPlex 5040 host; QEMU/KVM; Debian 13 guest with 2 virtual CPUs and 2 GiB RAM; virtio block and network devices; cloud-init seed device; QEMU GDB stub.
- **Achievements (reported):** Guest boots and accepts login; GEF connects to the guest kernel with symbols; project is available in the container over SSH through a jump host.
- **Achievements (verified from shared output):** `__x64_sys_openat` hardware breakpoint hit once; an SSH command to the container exited 0.
- **Plan (reported):** Exercise an eBPF program in the guest next session.
- **Unresolved:** See [ISSUES.md](../ISSUES.md).

## 2026-12-19

### System
- (verified) Launcher configures 2 vCPUs, host CPU passthrough and 4 GiB RAM. BCC and bpftrace package versions were checked. Temporary storage is tmpfs.
- (reported) Additional sessions motivated the memory increase.

### Lab
- (verified) Saved source contains the stack copy and trace.
- (reported) The literal version showed an empty child filename. The stack copy showed the identity utility. The cause is unconfirmed and a control is planned.

## 2026-12-21 — Lab 02

- (reported) The demonstration produced a root shell. Shared syscall and bpftrace output are summarized in [Lab 02](../reports/2026-12-21-lab-02-setuid-tracing.md).
## 2026-12-21 — Lab 01

- (verified) Unprivileged reproduction confirmed EFAULT for the null pointer and success for the stack copy. See [Lab 01](../reports/2026-12-21-lab-01-exec-tracing.md).
