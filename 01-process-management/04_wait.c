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
        printf("Child executing command\n");
        fflush(stdout);
        execlp("ls", "ls", "-l", (char *)NULL);
        perror("exec failed");
        _exit(1);
    }
    int status;
    printf("Parent waiting for child\n");
    if (waitpid(pid, &status, 0) == -1)
    {
        perror("waitpid failed");
        return 1;
    }
    if (WIFEXITED(status))
    {
        printf("Child exit code: %d\n",WEXITSTATUS(status));
    }
    else if (WIFSIGNALED(status))
    {
        printf("Child terminated by signal: %d\n",WTERMSIG(status));
    }
    return 0;
}