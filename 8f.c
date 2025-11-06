/*============================================================================
Name : 8f.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : 8. Write a separate program using signal system call to catch SIGVTALRM (using setitimer system call)
Date: 28th Sep, 2025
============================================================================
*/

#include <stdio.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>

void handler(int sig) {
    printf("Caught signal %d: SIGVTALRM (Virtual Timer)\n", sig);
}

int main() {
    struct itimerval timer;
    signal(SIGVTALRM, handler);

    timer.it_value.tv_sec = 0;
    timer.it_value.tv_usec = 500000; // 0.5 seconds of CPU time
    timer.it_interval.tv_sec = 0;
    timer.it_interval.tv_usec = 500000;

    setitimer(ITIMER_VIRTUAL, &timer, NULL);

    while (1); // busy loop to consume CPU time
    return 0;
}

/*
 * ./a.out
Caught signal 26: SIGVTALRM (Virtual Timer)
Caught signal 26: SIGVTALRM (Virtual Timer)
Caught signal 26: SIGVTALRM (Virtual Timer)

*/

