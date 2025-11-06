/*============================================================================
Name : 4.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : 4. Write a program to measure how much time is taken to execute 100 getppid() system calls. Use time stamp counter.
Date: 26th Sep, 2025
============================================================================
*/
#include <stdio.h>
#include <unistd.h>
#include <sys/time.h>

// using time stamp counter
unsigned long long rdtsc()
{
    unsigned long long dst;
    __asm__ __volatile__("rdtsc"
                         : "=A"(dst));
    return dst;
}

void main()
{
    long long int start, end;

    start = rdtsc();
    int iter = 1;
    while (iter <= 100)
    {
        getppid();
        iter += 1;
    }

    end = rdtsc();

    printf("cycles required : %llu\n", end - start);
}
/*./a.out
cycles required : 179940
*/
