#include <stdio.h>
#include <unistd.h>

int main(void)
{
    printf("Before exec: PID = %d\n", getpid());
    fflush(stdout);
    execlp("ls", "ls", "-l", (char *)NULL);
    perror("exec failed");
    return 1;
}