#include <stdio.h>
#include <unistd.h>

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

pid: 3318 -- comm: bash -- args->filename: ./exec_whoami
pid: 3319 -- comm: exec_whoami -- args->filename: /bin/whoami

*/

int main(void)
{
    int pid = fork();
    int rc = 0;

    if (pid == 0){
        char path[] = "/bin/whoami";
        char* margs[] = { path, NULL };
        rc = execve(path, margs, NULL);
        printf("We should not be able to see this (spooky).. rc: %d\n",rc);
    } else {
        printf("We are the parent~\n");
    }

    return rc;
}
