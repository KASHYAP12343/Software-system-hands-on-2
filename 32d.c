/*============================================================================
Name : 32d_remove_semaphore.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : Program to remove the previously created semaphore
Date: 30th Sep, 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/sem.h>

int main() {
    key_t key = ftok(".", 331); // same key used while creating semaphore

    // Get the semaphore ID
    int semid = semget(key, 1, 0);
    if (semid == -1) {
        perror("semget failed. Semaphore might not exist");
        exit(EXIT_FAILURE);
    }

    // Remove the semaphore
    if (semctl(semid, 0, IPC_RMID) == -1) {
        perror("Failed to remove semaphore");
        exit(EXIT_FAILURE);
    }

    printf("Semaphore with key %d removed successfully.\n", key);
    return 0;
}
/* ./a.out
Semaphore with key 1258504625 removed successfully.
*/
