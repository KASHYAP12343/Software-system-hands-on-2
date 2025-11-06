/*============================================================================
Name : 10b.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : 10. Write a separate program using sigaction system call to catch SIGINT
Date: 30th Sep, 2025
============================================================================
*/
#include <stdio.h>
#include <unistd.h>
#include <signal.h>
void print()
{
    printf("Caught SIGINT\n");
}
void main()
{
    int status;
    struct sigaction act;

    act.sa_handler = print; // function that replace default action of signal SIGSEGV
    act.sa_flags = 0;
    status = sigaction(SIGINT, &act, NULL);
    if (status == -1)
    {
        perror("Error while assigning signal handler!");
    }
    else
    {
        raise(SIGINT);
    }
}
/*./a.out
Caught SIGINT
*/
