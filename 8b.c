/*============================================================================
Name : 8b.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : 8. Write a separate program using signal system call to catch SIGINT
Date: 28th Sep, 2025
============================================================================
*/

#include <stdio.h>
#include <signal.h>
#include <unistd.h>

void handler(int sig) {
    printf("Caught signal %d: SIGINT (Interrupt from keyboard)\n", sig);
}

int main() {
    signal(SIGINT, handler);
    while (1) {
        printf("Running... Press Ctrl+C to trigger SIGINT\n");
        sleep(2);
    }
    return 0;
}

/*
 *  ./a.out
Running... Press Ctrl+C to trigger SIGINT
Running... Press Ctrl+C to trigger SIGINT
Running... Press Ctrl+C to trigger SIGINT
^CCaught signal 2: SIGINT (Interrupt from keyboard)

*/

