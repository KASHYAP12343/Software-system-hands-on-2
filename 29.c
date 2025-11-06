/*============================================================================
Name : 29.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : 29. Write a program to remove the message queue.
Date: 30th Sep, 2025
============================================================================
*/
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>

int main() {
    key_t key = ftok(".", 65);
    int msqid = msgget(key, IPC_CREAT | 0666);
    if(msqid == -1){
           perror("msqid : ");
           return 1;
    }
    printf("Message queue id (%d) generated. You can verify with ipcs -q in 10 sec\n", msqid);
    sleep(10);
    msgctl(msqid, IPC_RMID, NULL);
    printf("Message queue id (%d) removed.\n",msqid);

    return 0;
}

/*
 * ./a.out
Message queue id (9) generated. You can verify with ipcs -q in 10 sec
Message queue id (9) removed.

another terminal(verify)

ipcs -q

------ Message Queues --------
key        msqid      owner      perms      used-bytes   messages    
0x01030307 2          kashyapd   666        0            0           
0x41030307 9          kashyapd   666        0            0   

after 10 seconds

kashyapd@kashyapd-HP-Pavilion-Gaming-Laptop-15-ec1xxx:~/hands-on-2$ ipcs -q

------ Message Queues --------
key        msqid      owner      perms      used-bytes   messages    
0x01030307 2          kashyapd   666        0            0          
*/

