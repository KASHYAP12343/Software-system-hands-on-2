/*============================================================================
Name : 8d.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : 8. Write a separate program using signal system call to catch SIGALRM (using alarm system call)
Date: 28th Sep, 2025
============================================================================
*/

#include <stdio.h>
#include <signal.h>
#include <unistd.h>

void handler(int sig) {
    printf("Caught signal %d: SIGALRM (Alarm triggered)\n", sig);
}

int main() {
    signal(SIGALRM, handler);
    alarm(3); // triggers SIGALRM after 3 seconds
    printf("Waiting for alarm...\n");
    pause();  // wait for signal
    return 0;
}

/*
 * ./a.out
Waiting for alarm...
Caught signal 14: SIGALRM (Alarm triggered)

*/

