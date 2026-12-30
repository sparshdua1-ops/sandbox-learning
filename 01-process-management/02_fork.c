#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main(void)
{
    printf("Before fork: PID = %d\n", getpid());
    fflush(stdout);
    pid_t pid = fork();
    if (pid < 0)
    {
        perror("fork failed");
        return 1;
    }
    else if (pid == 0)
    {
        printf("Child: PID = %d, PPID = %d\n",getpid(), getppid());
    }
    else
    {
        printf("Parent: PID = %d, Child PID = %d\n",getpid(), pid);
    }
    sleep(30);
    return 0;
}