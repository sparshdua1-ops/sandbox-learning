#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main(void) {
    pid_t pid=getpid();
    pid_t ppid=getppid();
    printf("%d, %d\n",(int)pid,(int)ppid);
    sleep(30);
    return 0;
}