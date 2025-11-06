/*============================================================================
Name : 31.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : 31. Write a program to create a semaphore and initialize value to the semaphore
a. create a binary semaphore
b. create a counting semaphore
Date: 30th Sep, 2025
============================================================================
*/
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <stdlib.h>

union semun {
    int val;                // value for SETVAL
    struct semid_ds *buf;   // buffer for IPC_STAT, IPC_SET
    unsigned short *array;  // array for GETALL, SETALL
};

int main() {
    key_t key;
    int semid;
    union semun u;

    // 1. Create a unique key
    key = ftok(".", 65);

    // --------- Binary Semaphore ---------
    // Create semaphore set with 1 semaphore
    semid = semget(key, 1, 0666 | IPC_CREAT);
    if (semid == -1) {
        perror("semget");
        exit(1);
    }

    // Initialize semaphore value to 1 (binary semaphore)
    u.val = 1;
    semctl(semid, 0, SETVAL, u);
    printf("Binary semaphore created with value = %d\n", u.val);

    // --------- Counting Semaphore ---------
    // Create a different key for counting semaphore
    key_t key_count = ftok(".", 66);
    int semid_count = semget(key_count, 1, 0666 | IPC_CREAT);
    if (semid_count == -1) {
        perror("semget");
        exit(1);
    }

    // Initialize semaphore value to 5 (counting semaphore)
    u.val = 5;
    semctl(semid_count, 0, SETVAL, u);
    printf("Counting semaphore created with value = %d\n", u.val);

    return 0;
}
/*./a.out
Binary semaphore created with value = 1
Counting semaphore created with value = 5
*/
