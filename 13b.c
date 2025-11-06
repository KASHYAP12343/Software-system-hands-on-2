/*============================================================================
Name : 13b.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : Program to send SIGSTOP signal to another process.
Date: 25th Sep, 2025
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <PID>\n", argv[0]);
        return 1;
    }

    pid_t pid = atoi(argv[1]);

    if (kill(pid, SIGSTOP) == 0)
        printf("Sent SIGSTOP to process %d\n", pid);
    else
        perror("Failed to send SIGSTOP");

    return 0;
}
/*
 *  ./sender 8240
Sent SIGSTOP to process 8240

*/

