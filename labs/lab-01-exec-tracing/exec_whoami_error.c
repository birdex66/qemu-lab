#include <stdio.h>
#include <unistd.h>

int main(void)
{
    int pid = fork();
    int rc = 0;

    if (pid == 0){
        // char path[] = "/bin/whoami";
        // char* margs[] = { path, NULL };
        rc = execve(NULL, NULL, NULL);
        printf("We should not be able to see this (spooky).. rc: %d\n",rc);
    } else {
        printf("We are the parent~\n");
    }

    return rc;
}
