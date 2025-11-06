/*============================================================================
Name : 8a.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : 8. Write a separate program using signal system call to catch SIGSEGV
Date: 28th Sep, 2025
============================================================================
*/

#include <stdio.h>
#include <signal.h>
#include <stdlib.h>

void handler(int sig) {
    printf("Caught signal %d: SIGSEGV (Segmentation Fault)\n", sig);
    exit(1);
}

int main() {
    signal(SIGSEGV, handler);
    int *ptr = NULL;
    *ptr = 10; // causes segmentation fault
    return 0;
}

/*
 *  ./a.out
Caught signal 11: SIGSEGV (Segmentation Fault)
*/

