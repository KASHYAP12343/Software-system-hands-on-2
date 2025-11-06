/*============================================================================
Name : 8e.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : 8. Write a separate program using signal system call to catch SIGALRM (using setitimer system call)
Date: 28th Sep, 2025
============================================================================
*/

#include <stdio.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>

void handler(int sig) {
    printf("Caught signal %d: SIGALRM (from setitimer)\n", sig);
}

int main() {
    struct itimerval timer;
    signal(SIGALRM, handler);

    timer.it_value.tv_sec = 2;   // first trigger after 2 seconds
    timer.it_value.tv_usec = 0;
    timer.it_interval.tv_sec = 2; // repeat every 2 seconds
    timer.it_interval.tv_usec = 0;

    setitimer(ITIMER_REAL, &timer, NULL);
    while (1)
        pause();  // wait for signals
    return 0;
}

/*
 * ./a.out
Caught signal 14: SIGALRM (from setitimer)
Caught signal 14: SIGALRM (from setitimer)
Caught signal 14: SIGALRM (from setitimer)
Caught signal 14: SIGALRM (from setitimer)

*/

