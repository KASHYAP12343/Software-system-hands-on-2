/*============================================================================
Name : 32b.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : Protect shared memory from concurrent write access using semaphore
Date: 29th Sep, 2025
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <string.h>

// Define union semun for semctl
typedef union semun {
    int val;                   // Value for SETVAL
    struct semid_ds *buf;      // Buffer for IPC_STAT, IPC_SET
    unsigned short *array;     // Array for GETALL, SETALL
    struct seminfo *__buf;     // Buffer for IPC_INFO
} semun;

int main() {
    // Generate keys for shared memory and semaphore
    key_t shmkey = ftok(".", 65);
    key_t semkey = ftok(".", 331);

    // Create shared memory (size 1024 bytes)
    int shmid = shmget(shmkey, 1024, IPC_CREAT | 0666);
    if (shmid == -1) {
        perror("shmget");
        exit(1);
    }

    char *shmaddr = (char *)shmat(shmid, NULL, 0);
    if (shmaddr == (char *)-1) {
        perror("shmat");
        exit(1);
    }

    // Create semaphore
    int semid = semget(semkey, 1, 0);
    semun arg;
    if (semid == -1) {
        semid = semget(semkey, 1, IPC_CREAT | 0700);
        if (semid == -1) {
            perror("semget");
            exit(1);
        }
        arg.val = 1; // binary semaphore initialized to 1
        if (semctl(semid, 0, SETVAL, arg) == -1) {
            perror("semctl");
            exit(1);
        }
    }

    struct sembuf sem_op;
    sem_op.sem_num = 0;
    sem_op.sem_flg = 0;

    printf("Process %d waiting to enter critical section...\n", getpid());

    // Lock semaphore
    sem_op.sem_op = -1;
    semop(semid, &sem_op, 1);

    // ===== Critical Section =====
    printf("Process %d inside critical section\n", getpid());
    printf("Enter a message to write to shared memory: ");
    fflush(stdout);

    char buffer[256];
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\n")] = '\0';

    strncpy(shmaddr, buffer, 1024);
    printf("Process %d wrote to shared memory: %s\n", getpid(), shmaddr);
    sleep(5); // simulate long write

    printf("Process %d leaving critical section\n", getpid());
    // ============================

    // Unlock semaphore
    sem_op.sem_op = 1;
    semop(semid, &sem_op, 1);

    shmdt(shmaddr);

    return 0;
}
/*./a.out
Process 8828 waiting to enter critical section...
Process 8828 inside critical section
Enter a message to write to shared memory: hey
Process 8828 wrote to shared memory: hey
Process 8828 leaving critical section
*/
