/*============================================================================
Name : 9.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : 9. Write a program to ignore a SIGINT signal then reset the default action of the SIGINT signal - Use signal system call.
Date: 29th Sep, 2025
============================================================================
*/
#include <stdio.h>
#include <signal.h>
#include <unistd.h>

int main() {
    printf("Process started (PID = %d)\n", getpid());

    // Step 1: Ignore SIGINT
    signal(SIGINT, SIG_IGN);
    printf("SIGINT is now ignored. Try pressing Ctrl+C...\n");
    sleep(5); // give time to test ignoring

    // Step 2: Reset SIGINT to default action
    signal(SIGINT, SIG_DFL);
    printf("\nSIGINT reset to default. Try pressing Ctrl+C again...\n");
    sleep(5); // give time to test default

    printf("\nExiting normally.\n");
    return 0;
}
/*./a.out
Process started (PID = 5388)
SIGINT is now ignored. Try pressing Ctrl+C...
^C^C
SIGINT reset to default. Try pressing Ctrl+C again...
^C
*/
