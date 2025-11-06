
/*============================================================================
Name : 1c.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : 1. Write a separate program (for each time domain) to set an interval timer in 10 sec and 10 microsecond
c. ITIMER_PROF
Date: 25th Sep, 2025
============================================================================
*/
#include <stdio.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>

void handler(int sig) {
    printf("ITIMER_PROF expired!\n");
}

int main() {
    struct itimerval timer;

    signal(SIGPROF, handler);

    timer.it_value.tv_sec = 10;
    timer.it_value.tv_usec = 10;
    timer.it_interval.tv_sec = 10;
    timer.it_interval.tv_usec = 10;

    setitimer(ITIMER_PROF, &timer, NULL);

    printf("ITIMER_PROF timer started for 10s + 10us of CPU + system time\n");

    while(1) ; // Busy loop to consume CPU + system time

    return 0;
}
/*./a.out
ITIMER_PROF timer started for 10s + 10us of CPU + system time
ITIMER_PROF expired!
ITIMER_PROF expired!
*/
