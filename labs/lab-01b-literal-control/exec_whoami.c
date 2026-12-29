// compile with -O0 -DVER=0|1|2|3

#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

#define STR(x) #x
#define XSTR(x) STR(x)


#ifndef VER
#define VER 0
#endif


int main(void)
{
    const char* ro_path = "/bin/whoami";

    // parent reads literal
    #if VER == 2
        volatile const char c = *(volatile const char*) ro_path;
    #endif

    int pid = fork();
    int rc = 0; 
    
    if (pid == 0){
        
        #if VER == 0
        // literal is provided directly

            char *margs[] = {"/bin/whoami", NULL};
            rc = execve("/bin/whoami",margs,NULL);
            _exit(127);

        #elif VER == 1 || VER == 2
        
            #if VER == 1
            // child reads literal
                volatile const char c = *(volatile const char*) ro_path;
            #endif

            char* margs[] = { (char*) ro_path, NULL };
            rc = execve(ro_path, margs, NULL);
            _exit(127);

        #elif VER == 3
        // stack copy
        
            char path[] = "/bin/whoami";
            char* margs[] = { path, NULL };
            rc = execve(path, margs, NULL);
            _exit(127);
                    
        #else
        //wtf did you input???

            #pragma message("Unknown value for VER " XSTR(VER))
            printf("Child died manque.\n");
            _exit(127);
    
        #endif

        printf("execve() has failed for VER %d", VER);
    } else {
        printf("We are the parent :O\n");
    }

    
    return rc;
}
    // Syscall structures: /sys/kernel/debug/tracing/events/syscalls/
    
    /*
    
    debian@localhost:~/ebpf/labs/scripts$ sudo cat /sys/kernel/debug/tracing/events/syscalls/sys_enter_execve/format
    name: sys_enter_execve
    ID: 829
    format:
            field:unsigned short common_type;       offset:0;       size:2; signed:0;
            field:unsigned char common_flags;       offset:2;       size:1; signed:0;
            field:unsigned char common_preempt_count;       offset:3;       size:1; signed:0;
            field:int common_pid;   offset:4;       size:4; signed:1;
    
            field:int __syscall_nr; offset:8;       size:4; signed:1;
            field:const char * filename;    offset:16;      size:8; signed:0;
            field:const char *const * argv; offset:24;      size:8; signed:0;
            field:const char *const * envp; offset:32;      size:8; signed:0;
    
    print fmt: "filename: 0x%08lx, argv: 0x%08lx, envp: 0x%08lx", ((unsigned long)(REC->filename)), ((unsigned long)(REC->argv)), ((unsigned long)(REC->envp))
    
    debian@localhost:~/ebpf/labs/scripts$ sudo cat /sys/kernel/debug/tracing/events/syscalls/sys_exit_execve/format
    name: sys_exit_execve
    ID: 828
    format:
            field:unsigned short common_type;       offset:0;       size:2; signed:0;
            field:unsigned char common_flags;       offset:2;       size:1; signed:0;
            field:unsigned char common_preempt_count;       offset:3;       size:1; signed:0;
            field:int common_pid;   offset:4;       size:4; signed:1;
    
            field:int __syscall_nr; offset:8;       size:4; signed:1;
            field:long ret; offset:16;      size:8; signed:1;
    
    print fmt: "0x%lx", REC->ret
    
    */
    
    
    /*
    
    ; Assembly Dump, x86 Intel
    
    0000000000001169 <main>:
        1169:       55                      push   rbp
        116a:       48 89 e5                mov    rbp,rsp
        116d:       48 83 ec 30             sub    rsp,0x30
        1171:       e8 ea fe ff ff          call   1060 <fork@plt>
        1176:       89 45 f8                mov    DWORD PTR [rbp-0x8],eax
        1179:       c7 45 fc 00 00 00 00    mov    DWORD PTR [rbp-0x4],0x0
        1180:       83 7d f8 00             cmp    DWORD PTR [rbp-0x8],0x0
        1184:       75 5b                   jne    11e1 <main+0x78>
        1186:       48 b8 2f 62 69 6e 2f    movabs rax,0x6f68772f6e69622f ; push /bin/who to stack
        118d:       77 68 6f
        1190:       48 89 45 ec             mov    QWORD PTR [rbp-0x14],rax
        1194:       c7 45 f4 61 6d 69 00    mov    DWORD PTR [rbp-0xc],0x696d61 ; push ami to stack, creating /bin/whoami
        119b:       48 8d 45 ec             lea    rax,[rbp-0x14]
        119f:       48 89 45 d0             mov    QWORD PTR [rbp-0x30],rax
        11a3:       48 c7 45 d8 00 00 00    mov    QWORD PTR [rbp-0x28],0x0
        11aa:       00
        11ab:       48 8d 4d d0             lea    rcx,[rbp-0x30]
        11af:       48 8d 45 ec             lea    rax,[rbp-0x14]
        11b3:       ba 00 00 00 00          mov    edx,0x0
        11b8:       48 89 ce                mov    rsi,rcx
        11bb:       48 89 c7                mov    rdi,rax
        11be:       e8 8d fe ff ff          call   1050 <execve@plt>
    
    
    */
    
    
    /*
    
    BPFTrace:
    
    debian@localhost:~/ebpf/labs/scripts$ sudo bpftrace execve.bpf
    Attaching 2 probes...
    enter: pid: 2657 -- comm: bash -- args->filename: ../bin/exec_whoami_correct
    exit: pid: 2657 -- comm: exec_whoami_cor -- return_code: 0
    enter: pid: 2658 -- comm: exec_whoami_cor -- args->filename: /bin/whoami
    exit: pid: 2658 -- comm: whoami -- return_code: 0
    
    */