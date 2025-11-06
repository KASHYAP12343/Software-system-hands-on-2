/*============================================================================
Name : 7.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : 7. Write a simple program to print the created thread ids.
Date: 27th Sep, 2025
============================================================================
*/
#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

void *print(void *arg)
{
    printf("Printing from thread: %lu\n", pthread_self());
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

    // Wait for all threads to finish
    for (int i = 0; i < 3; i++) {
        pthread_join(threadID[i], NULL);
    }

    return 0;
}

/*./a.out
Printing from thread :124968505439936
Printing from thread :124968497047232
Printing from thread :124968352347840
*/
