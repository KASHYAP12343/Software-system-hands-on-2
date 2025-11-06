/*============================================================================
Name : 10c.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : 10. Write a separate program using sigaction system call to catch SIGFPE
Date: 30th Sep, 2025
============================================================================
*/
#include <stdio.h>
#include <unistd.h>
#include <signal.h>
void print()
{
    printf("Caught SIGFPE\n");
}
void main()
{
    int status;
    struct sigaction act;

    act.sa_handler = print; // function that replace default action of signal SIGSEGV
    act.sa_flags = 0;
    status = sigaction(SIGFPE, &act, NULL);
    if (status == -1)
    {
        perror("Error while assigning signal handler!");
    }
    else
    {
        raise(SIGFPE);
    }
}
/*./a.out
Caught SIGFPE
*/
