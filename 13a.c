/*============================================================================
Name : 13a.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : 13. Write two programs: first program is waiting to catch SIGSTOP signal
Date: 25th Sep, 2025
============================================================================
*/
// receiver.c
#include <stdio.h>
#include <signal.h>
#include <unistd.h>

void handler(int sig) {
    printf("Caught signal %d\n", sig);
}

int main() {
    printf("Receiver PID = %d\n", getpid());

    // Try to catch SIGSTOP (will not work)
    signal(SIGSTOP, handler);
    while(1)
    {
	    pause();
    }
    return 0;
}
/* cc 13a.c -o a.out
kashyapd@kashyapd-HP-Pavilion-Gaming-Laptop-15-ec1xxx:~/kashyap/hands-on-2$ ./a.out
Receiver PID = 8240

[2]+  Stopped                 ./a.out
*/
