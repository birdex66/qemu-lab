# Lab change notes

## 2026-12-17 — current status

Source: setup report and terminal output supplied by the user.

- **Hardware/setup (reported):** OptiPlex 5040 host; QEMU/KVM; Debian 13 guest with 2 virtual CPUs and 2 GiB RAM; virtio block and network devices; cloud-init seed device; QEMU GDB stub.
- **Achievements (reported):** Guest boots and accepts login; GEF connects to the guest kernel with symbols; project is available in the container over SSH through a jump host.
- **Achievements (verified from shared output):** `__x64_sys_openat` hardware breakpoint hit once; an SSH command to the container exited 0.
- **Plan (reported):** Exercise an eBPF program in the guest next session.
- **Unresolved:** See [ISSUES.md](../ISSUES.md).

## 2026-12-19 — tool and launcher update

- **Reported:** BCC and bpftrace installed; a bpftrace lab was performed. Lab files are being created in the guest temporary area.
- **Verified in launcher:** 2 vCPUs, host CPU passthrough and 4 GiB RAM; KVM, virtio and GDB options are present.
- **Verified on retry:** Lab source contains a saved `execve` trace of a fork and subsequent execution. A compiled executable is present; the starter source is empty.
- **Verified:** BCC packages are version 0.31.0+ds-7; bpftrace is 0.23.2-1. The guest temporary filesystem is tmpfs.
- **Reported:** The literal version produced an empty child filename; the stack copy version showed the identity utility. The page mapping explanation is a hypothesis.
- **Reported:** Memory was raised to accommodate additional SSH and editor sessions. A literal read before execution is the planned control.
