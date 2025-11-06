/*============================================================================
Name : 8g.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : 8. Write a separate program using signal system call to catch SIGPROF (using setitimer system call)
Date: 28th Sep, 2025
============================================================================
*/

#include <stdio.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>

void handler(int sig) {
    printf("Caught signal %d: SIGPROF (Profiling Timer)\n", sig);
}

int main() {
    struct itimerval timer;
    signal(SIGPROF, handler);

    timer.it_value.tv_sec = 1;
    timer.it_value.tv_usec = 0;
    timer.it_interval.tv_sec = 1;
    timer.it_interval.tv_usec = 0;

    setitimer(ITIMER_PROF, &timer, NULL);

    while (1); // consume CPU to trigger SIGPROF
    return 0;
}

/*
 * ./a.out
Caught signal 27: SIGPROF (Profiling Timer)
Caught signal 27: SIGPROF (Profiling Timer)
Caught signal 27: SIGPROF (Profiling Timer)

*/

