/*
============================================================================
Name : 1a.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : 1. Write a separate program (for each time domain) to set an interval timer in 10 sec and 10 microsecond
a. ITIMER_REAL
Date: 25th Sep, 2025
============================================================================
*/
#include <stdio.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>

void handler(int sig) {
    printf("ITIMER_REAL expired!\n");
}

int main() {
    struct itimerval timer;

    // Set up signal handler
    signal(SIGALRM, handler);

    // Set timer interval and initial value (10 sec + 10 microseconds)
    timer.it_value.tv_sec = 10;
    timer.it_value.tv_usec = 10;
    timer.it_interval.tv_sec = 10;   // repeated interval
    timer.it_interval.tv_usec = 10;

    // Start the timer
    setitimer(ITIMER_REAL, &timer, NULL);

    printf("ITIMER_REAL timer started for 10s + 10us\n");
    while(1) pause(); // Wait for signal

    return 0;
}
/* ./a.out
ITIMER_REAL timer started for 10s + 10us
ITIMER_REAL expired!
ITIMER_REAL expired!
ITIMER_REAL expired!
*/
