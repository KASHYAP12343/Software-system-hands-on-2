/*
 ============================================================================
 Name        : 32c.c
 Author      : Kashyap Dhameliya
 Roll Number : MT2025063
 Description : Write a program to implement semaphore to protect any critical section.
               c. protect multiple pseudo resources ( may be two) using counting semaphore
 Date        : 26 Sep, 2025
 ============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/sem.h>

union semun {
    int data;
    struct semid_ds *buf;
    unsigned short *array;
};

int main() {
    key_t key = ftok(".", 'c');

    int sem_id = semget(key, 1, IPC_CREAT | 0666);
    union semun arg;
    arg.data = 2;
    semctl(sem_id, 0, SETVAL, arg);

    struct sembuf p = {0, -1, 0}, v = {0, 1, 0};

    printf("Press Enter to enter in Critical Section...\n");
    getchar();
    printf("Waiting..\n");

    semop(sem_id, &p, 1);
    printf("Process %d is using one resource\n", getpid());

    printf("Press Enter to exit from Critical Section...\n");
    getchar();

    printf("Process %d is exited from Critical Section.\n", getpid());
    semop(sem_id, &v, 1);  // release resource

    return 0;
}
/*./a.out
Press Enter to enter in Critical Section...

Waiting..
Process 10919 is using one resource
Press Enter to exit from Critical Section...

Process 10919 is exited from Critical Section.

*/ 
