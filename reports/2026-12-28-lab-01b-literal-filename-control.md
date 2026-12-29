# Lab 01b: literal-filename control for the empty `execve` trace

Draft status: written from the user's chat and pasted terminal output. Every claim below is labeled **reported**, **unknown**, or **hypothesis**. Nothing is marked **verified**, because the guest was not inspected for this draft. Re-check in the guest before upgrading any label.

## Summary

Lab 01 left one open issue: a `bpftrace` probe on `sys_enter_execve` printed an empty filename for a child process that executed a string literal, but printed the name correctly when the path was copied to the stack first. This lab isolates the cause with four builds of one C program, 50 runs each.

- **Result (reported):** the empty filename tracks one variable, whether the *child* process read the literal before `execve`. A read in the parent had no effect. Results were all-or-nothing (50 of 50 per variant), not mixed.
- **Interpretation (hypothesis):** the probe reads the user-space path without being able to fault the page in, and the child's page table does not yet map the literal's page.
- **Side finding (reported):** the `sched_process_exec` probe printed wrong filenames with no error. It is not usable as written.
- **Not yet run:** a kernel-memory control using `kprobe:security_bprm_check`. The script is a draft.

## Changes

All reported, not inspected by the agent. Source lives in the user's guest account, not `/tmp/ebpf`; the agent should locate it before copying.

- New C program with a compile-time switch, `-DVER=0..3`: direct literal, child reads literal, parent reads literal, stack copy.
- A Makefile with one target per variant (`directLiteral`, `childReadsLiteral`, `parentReadsLiteral`, `stackCopy`).
- A Python harness (pwntools) that builds each variant, starts `bpftrace`, runs the binary 50 times, and writes a timestamped log.
- `execve.bpf` extended with `sched_process_exec` and `sys_exit_execve` probes alongside the entry probe.

## Reason

To explain the Lab 01 "trace discrepancy" with a controlled experiment instead of a single run. This matters for the thesis because the telemetry sensor must be shown to fail visibly or not at all. A silent miss would corrupt any baseline built from it.

## Commands used

All reported. These changed state in the guest:

- `make clean` and `make <target>` (rebuilds `exec_whoami`).
- `sudo bpftrace execve.bpf` (started once per variant by the harness).
- The harness itself, which runs `exec_whoami` 50 times per variant and writes a log file in the working directory.

Unknown: whether the harness left `bpftrace` processes running. It does not stop them. Check with `pgrep bpftrace`.

## Verification

| Variant | Child's `sys_enter_execve` filename | Label |
|---|---|---|
| 0, direct literal | empty, 50 of 50 | reported |
| 1, child reads literal | `/bin/whoami`, 50 of 50 | reported |
| 2, parent reads literal | empty, 50 of 50 | reported |
| 3, stack copy | `/bin/whoami`, 50 of 50 | reported |

- The counts came from pid ranges (each section spans 100 pids, 50 iterations, no gaps visible). **Unknown** until recounted from the saved log in code.
- Not yet recorded: kernel version, `bpftrace` version, `gcc` version. Earlier snapshots report bpftrace 0.23.2 and BCC 0.31.0 (reported).
- Unknown: whether variant 3's path is built on the stack. Confirm with `objdump -d`.
- Unrelated path fragments appear in the raw log. Summarize counts; do not copy the raw log wholesale.

## What this teaches

- **Syscall entry probes read user memory.** `execve` passes a user-space pointer. `str()` on it uses a user-memory read, which (hypothesis) cannot take a page fault in this probe context. If the page is not mapped in that process, the read fails.
- **Why a child can lack the page (hypothesis, from memory, unverified).** After `fork`, the kernel may skip copying page-table entries for file-backed private mappings such as `.rodata`, and fill them in lazily on first access. The child has not touched the literal, so no entry exists. A parent read populates only the parent's tables. This predicts the observed variant 2 result, but the mechanism itself is not observed.
- **Why the stack copy works.** It is anonymous memory the process just wrote, so it is mapped.
- **Why `strace` may show the name (hypothesis).** `ptrace`-based reads can fault pages in.
- **The failure is silent.** A failed read yields an empty string, indistinguishable from a real empty one. For thesis telemetry this is a false-negative risk, since a missing field looks like missing data.
- **Security practice.** Syscall-entry arguments sit in user memory, where they can be unmapped or modified. Hooks that read the kernel's own copy (for example an LSM-adjacent hook such as `security_bprm_check`) avoid both problems. For attribution, prefer them over entry probes.
- **Worth noting:** the parent-side read changing nothing is the result that could have refuted H1, and it did not. One kernel and one run of 50 per variant is not strong evidence, so keep the wording at "consistent with".

## Experiments to try next

1. **Kernel-memory control.** Hypothesis: for variants 0 and 2, a probe on `security_bprm_check` prints `/bin/whoami` while the entry probe stays empty. If both are empty, the hook or struct handling is wrong. First confirm the symbol: `bpftrace -l 'kprobe:security_bprm*'`. Untested draft:
   ```
   kprobe:security_bprm_check
   {
     $b = (struct linux_binprm *)arg0;
     printf("bprm: pid: %d -- comm: %s -- filename: %s\n", pid, comm, str($b->filename));
   }
   ```
   The struct may need BTF or `#include <linux/binfmts.h>` with kernel headers.
2. **Direct mechanism evidence.** Hypothesis: the present bit for the literal's page in `/proc/self/pagemap` is 0 in the child for variants 0 and 2, and 1 for variant 1. Read it from the child using a stack-built path. Unsure whether it is readable unprivileged. Run as root if needed.
3. **Cross-check with `strace -f`** on variant 0. Hypothesis: it shows the name every time.
4. **Diagnose `sched_process_exec`.** Run `bpftrace -lv tracepoint:sched:sched_process_exec`. Hypothesis: `filename` is a `__data_loc` offset/length integer that `str()` mishandles. Evidence: the field's type in the listing, and correct output once decoded properly.

## Open issues

- Mechanism for the empty read is unconfirmed (hypothesis only).
- `sched_process_exec` `str(args->filename)` printed empty or a 63-character fragment of an unrelated path (reported). Cause unknown. Stale buffer content is one possibility. Do not use that field.
- The harness filter `b'exec_whoami' in f` drops the child's `sched_exec` and `exit` lines, because the child's `comm` is already `whoami`. Filter on `whoami` instead.
- The harness never stops `bpftrace`. Unknown how many are still running.
- Variants 0 and 2 differ in more than the read (a direct literal vs a `ro_path` variable). The variant 1 vs 2 comparison is the clean one.
- Update the Lab 01 "trace discrepancy" entry to "partially explained; hypothesis supported, mechanism unconfirmed".
