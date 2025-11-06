/*============================================================================
Name : 11.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : 11. Write a program to ignore a SIGINT signal then reset the default action of the SIGINT signal - use sigaction system call.
Date: 30th Sep, 2025
============================================================================
*/
#include <stdio.h>
#include <signal.h>
#include <unistd.h>

int main() {
    struct sigaction sa;

    printf("Process started (PID = %d)\n", getpid());

    // Step 1: Ignore SIGINT (Ctrl+C)
    sa.sa_handler = SIG_IGN;          // ignore handler
    sigemptyset(&sa.sa_mask);         // no signals blocked
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);

    printf("SIGINT is now ignored. Try pressing Ctrl+C...\n");
    sleep(10); // give time to test

    // Step 2: Reset SIGINT to default action
    sa.sa_handler = SIG_DFL;          // default handler
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);

    printf("\nSIGINT reset to default. Try pressing Ctrl+C again...\n");
    sleep(10); // give time to test

    printf("\nExiting normally.\n");
    return 0;
}
/*
./a.out
Process started (PID = 5585)
SIGINT is now ignored. Try pressing Ctrl+C...
^C^C
SIGINT reset to default. Try pressing Ctrl+C again...

Exiting normally.
  */
