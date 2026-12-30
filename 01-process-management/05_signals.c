#include <stdio.h>
#include <unistd.h>
#include <signal.h>

volatile sig_atomic_t running = 1;

void handle_signal(int sig)
{
    (void)sig;
    running = 0;
}
int main(void)
{
    signal(SIGTERM, handle_signal);
    printf("Process running. PID = %d\n", getpid());
    fflush(stdout);
    while (running)
    {
        sleep(1);
    }
    printf("SIGTERM received. Cleaning up and exiting.\n");
    return 0;
}