/*============================================================================
Name : 8c.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : 8. Write a separate program using signal system call to catch SIGFPE
Date: 28th Sep, 2025
============================================================================
*/

#include <stdio.h>
#include <signal.h>
#include <stdlib.h>

void handler(int sig) {
    printf("Caught signal %d: SIGFPE (Floating Point Exception)\n", sig);
    exit(1);
}

int main() {
    signal(SIGFPE, handler);
    int a = 5, b = 0;
    int c = a / b; // division by zero
    return 0;
}

/*
 * ./a.out
Caught signal 8: SIGFPE (Floating Point Exception)

*/

