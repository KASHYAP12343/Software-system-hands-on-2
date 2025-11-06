/*============================================================================
Name : 6.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : 6. Write a simple program to create three threads.
Date: 27th Sep, 2025
============================================================================
*/
#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

void *print(void *arg)
{
    printf("Printing from thread\n");
    return NULL;
}

int main()
{
    pthread_t threadID[3];
    int pstatus;

    for (int i = 0; i < 3; i++) {
        pstatus = pthread_create(&threadID[i], NULL, print, NULL);
        if (pstatus != 0) {
            perror("Error while creating thread");
            _exit(1);
        }
    }
        for (int i = 0; i < 3; i++) {
        pthread_join(threadID[i], NULL);
    }
    return 0;
}

/*./a.out
Printing from thread
Printing from thread
Printing from thread*/
