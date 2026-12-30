#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void)
{
    pid_t pid = fork();
    if (pid < 0)
    {
        perror("fork failed");
        return 1;
    }
    if (pid == 0)
    {
        printf("Child exiting\n");
        return 0;
    }
    printf("Parent sleeping before waitpid\n");
    sleep(30);
    waitpid(pid, NULL, 0);
    printf("Child reaped\n");
    return 0;
}