/*============================================================================
Name : 1b.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : 1. Write a separate program (for each time domain) to set an interval timer in 10 sec and 10 microsecond
b. ITIMER_VIRTUAL
Date: 25th Sep, 2025
============================================================================
*/
#include <stdio.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>

void handler(int sig) {
    printf("ITIMER_VIRTUAL expired!\n");
}

int main() {
    struct itimerval timer;

    signal(SIGVTALRM, handler);

    timer.it_value.tv_sec = 10;
    timer.it_value.tv_usec = 10;
    timer.it_interval.tv_sec = 10;
    timer.it_interval.tv_usec = 10;

    setitimer(ITIMER_VIRTUAL, &timer, NULL);

    printf("ITIMER_VIRTUAL timer started for 10s + 10us of CPU time\n");

    while(1) ; // Busy loop to consume CPU time

    return 0;
}
/*./a.out
ITIMER_VIRTUAL timer started for 10s + 10us of CPU time
ITIMER_VIRTUAL expired!
ITIMER_VIRTUAL expired!
*/
